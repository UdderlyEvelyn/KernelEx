/* Satisfy the console crt0.obj pulled in by LIBC.LIB. The DLL startup is
 * provided by kexcrt, so this main() is never called. */
extern "C" int main(void)
{
	return 0;
}
