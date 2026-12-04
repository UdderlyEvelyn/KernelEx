/*
 *  KernelEx
 *  Copyright (C) 2008, Xeno86
 *  Copyright (C) 2015, jumper
 *
 *  This file is part of KernelEx source code.
 *
 *  KernelEx is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published
 *  by the Free Software Foundation; version 2 of the License.
 *
 *  KernelEx is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with GNU Make; see the file COPYING.  If not, write to
 *  the Free Software Foundation, 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 */

#include "common.h"

    UNIMPL_FUNC(CreateHardLinkA, 3);
    UNIMPL_FUNC(CreateHardLinkW, 3);
    UNIMPL_FUNC(IsValidLanguageGroup, 2);
    UNIMPL_FUNC(ReplaceFileA, 6);
    UNIMPL_FUNC(ReplaceFileW, 6);
 rseUNIMPL_FUNC(HeapSetInformation,    0, 4, 120);  //z4e
 rseUNIMPL_FUNC(HeapQueryInformation,  0, 5, 120);  //z5e ;Slimboat 1.50
    UNIMPL_FUNC(GetProcessIoCounters, 2);
    UNIMPL_FUNC(RtlCaptureStackBackTrace, 4);
    UNIMPL_FUNC(GetComputerNameExA, 3);
    UNIMPL_FUNC(GetComputerNameExW, 3);
    UNIMPL_FUNC(SetDllDirectoryA, 1);
    UNIMPL_FUNC(SetDllDirectoryW, 1);

/* Activation Context (ActCtx) */
rseUNIMPL_FUNC(ActivateActCtx,            1, 2, 0  );  //o2e0
 rsUNIMPL_FUNC(AddRefActCtx,              0, 1     );  //z1
rseUNIMPL_FUNC(CreateActCtxA,       [esp+4], 1, 0  );  //p1e0
rseUNIMPL_FUNC(CreateActCtxW,       [esp+4], 1, 0  );  //p1e0
rseUNIMPL_FUNC(DeactivateActCtx,          1, 2, 0  );  //o2e0
rseUNIMPL_FUNC(FindActCtxSectionGui_,     0, 5, 120);  //f5e
rseUNIMPL_FUNC(FindActCtxSectionStringA,  0, 5, 120);  //f5e
rseUNIMPL_FUNC(FindActCtxSectionStrin_W,  1, 5, 0  );  //o5e0
/* MAKE_EXPORT FindActCtxSectionStrin_W=FindActCtxSectionStrin#W */
rseUNIMPL_FUNC(GetCurrentActCtx,          0, 1, 120);  //f1e
 rsUNIMPL_FUNC(IsolationAwareCleanup,     0, 0     );  //z0
rseUNIMPL_FUNC(QueryActCtxSettingsW,      1, 7, 0  );  //o7e0
rseUNIMPL_FUNC(QueryActCtxW,              1, 7, 0  );  //o7e0
 rsUNIMPL_FUNC(ReleaseActCtx,             0, 1     );  //z1
rseUNIMPL_FUNC(ZombifyActCtx,             1, 1, 0  );  //o1e0

/* SList */
 rsUNIMPL_FUNC(InitializeSListHead, 0, 1);
 rsUNIMPL_FUNC(InterlockedFlushSList, 0, 1);
 rsUNIMPL_FUNC(InterlockedPopEntrySList, 0, 1);
 rsUNIMPL_FUNC(InterlockedPushEntrySList, 0, 2);
 rsUNIMPL_FUNC(QueryDepthSList, 0, 1);

