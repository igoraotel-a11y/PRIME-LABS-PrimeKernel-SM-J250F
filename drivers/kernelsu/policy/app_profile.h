#ifndef __KSU_H_APP_PROFILE
#define __KSU_H_APP_PROFILE

#include "uapi/app_profile.h"

/* ARM32 thread_info.flags has 32 bits. Bit 22 is unused by this tree. */
#define TIF_KSU_DISABLE_ESCAPE_WITH_ROOT 22

// Escalate current process to root with the appropriate profile
int escape_with_root_profile(void);

void escape_to_root_for_init(void);

#endif
