/*
 *  Kstub825 clean-room reconstruction
 *
 *  Based on the public Kstub825.ini format and Ghidra decompilation of the
 *  26pre2 Kstub825.dll. This is a clean-room implementation: no original
 *  kstub source was available. Only the apilib contract in
 *  common/kexcoresdk.h and the documented INI behaviours are reproduced.
 *
 *  GPL-2.0; part of the KernelEx source tree.
 */

#include <windows.h>
#include <string.h>
#include "../../common/kexcoresdk.h"

#define MAX_SECTIONS      100
#define MAX_DEFS          1200
#define INI_BUF_SIZE      0x8000
#define NAME_POOL_SIZE    0x8000
#define CODE_SIZE         0x10000

typedef struct _KEX_STUB_DEF
{
	char* name;
	unsigned short ord;
	int is_ordinal;
	unsigned long addr;
	unsigned long ret_lo;
	unsigned long ret_hi;
	int has_ret_hi;
	int return_param1;
	unsigned short stack_pop;
	unsigned long error_code;
	int set_error;
	FARPROC forward;
} KEX_STUB_DEF;

typedef struct _KEX_SECTION
{
	char* target;
	int named_start;
	int named_count;
	int ordinal_start;
	int ordinal_count;
} KEX_SECTION;

static KEX_STUB_DEF defs[MAX_DEFS];
static int def_count = 0;
static KEX_SECTION sections[MAX_SECTIONS];
static int section_count = 0;

static apilib_named_api named_apis[MAX_DEFS];
static apilib_unnamed_api ordinal_apis[MAX_DEFS];
static apilib_api_table api_table[MAX_SECTIONS + 1];

static char ini_path[MAX_PATH];
static char section_names[INI_BUF_SIZE];
static char section_lines[INI_BUF_SIZE];
static char name_pool[NAME_POOL_SIZE];
static int name_pool_used = 0;

static unsigned char* code_base = NULL;
static int code_used = 0;
static int initialized = 0;
static HINSTANCE g_hinst = NULL;

static char* pool_str(const char* s)
{
	int len = (int)strlen(s) + 1;
	char* dst;
	if (name_pool_used + len > NAME_POOL_SIZE)
		return NULL;
	dst = name_pool + name_pool_used;
	memcpy(dst, s, len);
	name_pool_used += len;
	return dst;
}

static void skip_spaces(const char** p)
{
	while (**p == ' ' || **p == '\t')
		(*p)++;
}

static unsigned long parse_dec(const char** p)
{
	unsigned long v = 0;
	while (**p >= '0' && **p <= '9')
	{
		v = v * 10 + (unsigned long)(**p - '0');
		(*p)++;
	}
	return v;
}

static void parse_ret(const char** p, KEX_STUB_DEF* d)
{
	const char* s = *p;
	if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
	{
		unsigned long lo = 0, hi = 0;
		int nibbles = 0;
		s += 2;
		while (1)
		{
			unsigned long nib;
			if (*s >= '0' && *s <= '9') nib = (unsigned long)(*s - '0');
			else if (*s >= 'a' && *s <= 'f') nib = (unsigned long)(*s - 'a' + 10);
			else if (*s >= 'A' && *s <= 'F') nib = (unsigned long)(*s - 'A' + 10);
			else break;
			if (nibbles < 8) lo = (lo << 4) | nib;
			else hi = (hi << 4) | nib;
			nibbles++;
			s++;
		}
		d->ret_lo = lo;
		if (hi != 0 || nibbles > 8)
		{
			d->ret_hi = hi;
			d->has_ret_hi = 1;
		}
	}
	else
	{
		int neg = 0;
		if (*s == '-') { neg = 1; s++; }
		d->ret_lo = parse_dec(&s);
		if (neg) d->ret_lo = (unsigned long)(-(long)d->ret_lo);
	}
	*p = s;
}

/* Parse the value part of an INI definition. */
static void parse_value(KEX_STUB_DEF* d, const char* key, const char* value)
{
	const char* p = value;
	skip_spaces(&p);

	if (p[0] == '=' && p[1] == '>')
	{
		char lib[64], func[128];
		const char* colon;
		p += 2;
		colon = strchr(p, ':');
		if (colon)
		{
			int n = (int)(colon - p);
			if (n >= (int)sizeof(lib)) n = sizeof(lib) - 1;
			memcpy(lib, p, n); lib[n] = 0;
			p = colon + 1;
		}
		else
		{
			lstrcpynA(lib, "Msvcrt", sizeof(lib));
		}
		/* strip flags/comments from function name */
		{
			char* q = (char*)strpbrk(p, "?!; ");
			int n;
			if (!q)
			{
				n = (int)strlen(p);
				if (n >= (int)sizeof(func)) n = sizeof(func) - 1;
				memcpy(func, p, n); func[n] = 0;
			}
			else
			{
				n = (int)(q - p);
				if (n >= (int)sizeof(func)) n = sizeof(func) - 1;
				memcpy(func, p, n); func[n] = 0;
			}
		}
		if (!lib[0]) lstrcpynA(lib, "Msvcrt", sizeof(lib));
		if (!func[0]) lstrcpynA(func, key, sizeof(func));
		{
			HMODULE h = LoadLibraryA(lib);
			if (h) d->forward = GetProcAddress(h, func);
		}
		if (!d->forward)
		{
			/* unresolved forward behaves as E_NOTIMPL */
			d->ret_lo = 0x80004001L;
			d->stack_pop = 0;
		}
		return;
	}

	/* Shortcut codes: e,h,n,o,t,f,v,z,p plus optional stack-pop digits. */
	switch (p[0] | 0x20)
	{
	case 'e': d->ret_lo = ERROR_CALL_NOT_IMPLEMENTED; d->set_error = 1;
		d->error_code = ERROR_CALL_NOT_IMPLEMENTED; p++; break;
	case 'h': d->ret_lo = 0x80004001L; p++; break;
	case 'n': d->ret_lo = 0xc0000002L; p++; break;
	case 'o': d->ret_lo = 1; p++; break;
	case 't': d->ret_lo = (unsigned long)-1; p++; break;
	case 'f':
	case 'v':
	case 'z': d->ret_lo = 0; p++; break;
	case 'p': d->return_param1 = 1; p++; break;
	case 'r':
	{
		p++;
		skip_spaces(&p);
		parse_ret(&p, d);
		/* optional SetLastError value: r#s#[e#] */
		while (*p && *p != 's' && *p != 'e') p++;
		if (*p == 's')
		{
			p++;
			d->stack_pop = (unsigned short)parse_dec(&p);
		}
		if (*p == 'e')
		{
			p++;
			d->error_code = parse_dec(&p);
			if (!d->error_code) d->error_code = ERROR_CALL_NOT_IMPLEMENTED;
			d->set_error = 1;
		}
		return;
	}
	default:
		d->ret_lo = 0x80004001L;
		d->stack_pop = 0;
		return;
	}
	/* trailing stack-pop digits after a shortcut, then optional e[code] */
	skip_spaces(&p);
	d->stack_pop = (unsigned short)parse_dec(&p);
	if ((*p | 0x20) == 'e')
	{
		p++;
		d->error_code = parse_dec(&p);
		if (!d->error_code) d->error_code = ERROR_CALL_NOT_IMPLEMENTED;
		d->set_error = 1;
	}
}

static void emit32(unsigned char* p, int* off, unsigned long v)
{
	p[(*off)++] = (unsigned char)(v & 0xff);
	p[(*off)++] = (unsigned char)((v >> 8) & 0xff);
	p[(*off)++] = (unsigned char)((v >> 16) & 0xff);
	p[(*off)++] = (unsigned char)((v >> 24) & 0xff);
}

static unsigned long emit_stub(KEX_STUB_DEF* d)
{
	unsigned char* p;
	int off = 0;
	if (!code_base)
		return 0;
	if (code_used + 64 > CODE_SIZE)
		return 0;
	p = code_base + code_used;

	if (d->forward)
	{
		p[off++] = 0xb8; /* mov eax, imm32 */
		emit32(p, &off, (unsigned long)d->forward);
		p[off++] = 0xff; p[off++] = 0xe0; /* jmp eax */
	}
	else
	{
		if (d->set_error)
		{
			static FARPROC sle = NULL;
			long rel;
			if (!sle)
				sle = GetProcAddress(GetModuleHandleA("kernel32.dll"), "SetLastError");
			if (sle)
			{
				p[off++] = 0x68; /* push imm32 */
				emit32(p, &off, d->error_code);
				p[off++] = 0xe8; /* call rel32 */
				rel = (long)((unsigned long)sle - (unsigned long)(p + off + 4));
				emit32(p, &off, (unsigned long)rel);
			}
		}
		if (d->return_param1)
		{
			p[off++] = 0x8b; p[off++] = 0x44; p[off++] = 0x24; p[off++] = 0x04;
		}
		else
		{
			if (d->has_ret_hi)
			{
				p[off++] = 0xba; /* mov edx, imm32 */
				emit32(p, &off, d->ret_hi);
			}
			p[off++] = 0xb8; /* mov eax, imm32 */
			emit32(p, &off, d->ret_lo);
		}
		if (d->stack_pop)
		{
			p[off++] = 0xc2; /* ret imm16 */
			p[off++] = (unsigned char)((d->stack_pop * 4) & 0xff);
			p[off++] = (unsigned char)((d->stack_pop * 4) >> 8);
		}
		else
		{
			p[off++] = 0xc3; /* ret */
		}
	}
	code_used += off;
	return (unsigned long)p;
}

static int is_ordinal_key(const char* key)
{
	const char* p = key;
	if (*p < '0' || *p > '9') return 0;
	while (*p)
	{
		if (*p < '0' || *p > '9') return 0;
		p++;
	}
	return 1; /* Kstub825 requires leading zeroes for ordinals */
}

static void sort_named(apilib_named_api* a, int n)
{
	int i, j;
	for (i = 1; i < n; i++)
	{
		apilib_named_api t = a[i];
		for (j = i; j > 0 && lstrcmpA(a[j - 1].name, t.name) > 0; j--)
			a[j] = a[j - 1];
		a[j] = t;
	}
}

static void sort_ordinal(apilib_unnamed_api* a, int n)
{
	int i, j;
	for (i = 1; i < n; i++)
	{
		apilib_unnamed_api t = a[i];
		for (j = i; j > 0 && a[j - 1].ord > t.ord; j--)
			a[j] = a[j - 1];
		a[j] = t;
	}
}

static void set_ini_filename(const char* name)
{
	char* slash = strrchr(ini_path, '\\');
	if (slash)
		lstrcpynA(slash + 1, name, MAX_PATH - (int)(slash + 1 - ini_path));
	else
		lstrcpynA(ini_path, name, MAX_PATH);
}

static void find_ini(void)
{
	char* dot;
	GetModuleFileNameA(g_hinst, ini_path, MAX_PATH);
	dot = strrchr(ini_path, '.');
	if (dot) lstrcpynA(dot, ".ini", 5);
	if (GetFileAttributesA(ini_path) != INVALID_FILE_ATTRIBUTES)
		return;
	set_ini_filename("Kexstubs.ini");
	if (GetFileAttributesA(ini_path) != INVALID_FILE_ATTRIBUTES)
		return;
	set_ini_filename("stubs.ini");
}

static void build_tables(void)
{
	char* sec;
	DWORD nsec;
	int i;

	find_ini();
	if (GetFileAttributesA(ini_path) == INVALID_FILE_ATTRIBUTES)
		return;

	nsec = GetPrivateProfileSectionNamesA(section_names, sizeof(section_names), ini_path);
	for (sec = section_names; *sec && section_count < MAX_SECTIONS; sec += lstrlenA(sec) + 1)
	{
		KEX_SECTION* s;
		char* line;
		int named_start, ordinal_start;
		DWORD nlines;

		if (!*sec || sec[0] == '#') continue;
		nlines = GetPrivateProfileSectionA(sec, section_lines, sizeof(section_lines), ini_path);
		if (!nlines) continue;

		s = &sections[section_count];
		memset(s, 0, sizeof(*s));
		s->target = pool_str(sec);
		if (!s->target) break;
		named_start = def_count;
		ordinal_start = def_count;

		for (line = section_lines; *line && def_count < MAX_DEFS; )
		{
			char* next = line + lstrlenA(line) + 1;
			char* eq;
			char* key;
			KEX_STUB_DEF* d;
			if (!*line || line[0] == ';' || line[0] == ' ' || line[0] == '#') { line = next; continue; }
			eq = strchr(line, '=');
			if (!eq) { line = next; continue; }
			*eq = 0;
			key = line;
			d = &defs[def_count];
			memset(d, 0, sizeof(*d));
			d->ret_lo = 0x80004001L; /* default E_NOTIMPL */
			if (is_ordinal_key(key))
			{
				const char* pkey = key;
				d->is_ordinal = 1;
				d->ord = (unsigned short)parse_dec(&pkey);
			}
			else
			{
				d->name = pool_str(key);
				if (!d->name) { line = next; continue; }
			}
			parse_value(d, d->name ? d->name : key, eq + 1);
			d->addr = emit_stub(d);
			def_count++;
			line = next;
		}

		/* build named and ordinal segments */
		s->named_start = named_start;
		s->ordinal_start = ordinal_start;
		for (i = named_start; i < def_count; i++)
		{
			KEX_STUB_DEF* d = &defs[i];
			if (!d->is_ordinal && d->addr)
			{
				named_apis[s->named_count].name = d->name;
				named_apis[s->named_count].addr = d->addr;
				s->named_count++;
			}
			else if (d->is_ordinal && d->addr)
			{
				ordinal_apis[s->ordinal_count].ord = d->ord;
				ordinal_apis[s->ordinal_count].addr = d->addr;
				s->ordinal_count++;
			}
		}
		sort_named(named_apis + s->named_start, s->named_count);
		sort_ordinal(ordinal_apis + s->ordinal_start, s->ordinal_count);
		section_count++;
	}

	for (i = 0; i < section_count; i++)
	{
		api_table[i].target_library = sections[i].target;
		api_table[i].named_apis = named_apis + sections[i].named_start;
		api_table[i].named_apis_count = sections[i].named_count;
		api_table[i].ordinal_apis = ordinal_apis + sections[i].ordinal_start;
		api_table[i].ordinal_apis_count = sections[i].ordinal_count;
	}
	memset(&api_table[section_count], 0, sizeof(api_table[section_count]));
}

extern "C" __declspec(dllexport)
const apilib_api_table* get_api_table(void)
{
	if (!initialized)
	{
		code_base = (unsigned char*)VirtualAlloc(NULL, CODE_SIZE,
			MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
		build_tables();
		initialized = 1;
	}
	return api_table;
}

BOOL APIENTRY DllMain(HINSTANCE hinst, DWORD reason, LPVOID reserved)
{
	(void)reserved;
	if (reason == DLL_PROCESS_ATTACH)
	{
		g_hinst = hinst;
		DisableThreadLibraryCalls(hinst);
	}
	return TRUE;
}
