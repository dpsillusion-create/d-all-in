#pragma once

#include "CoreMinimal.h"

ARKFALL_API DECLARE_LOG_CATEGORY_EXTERN(LogArk, Log, All);
ARKFALL_API DECLARE_LOG_CATEGORY_EXTERN(LogArkNet, Log, All);

/** "Server" / "Client" / "Standalone" for log output. */
#define ARK_NETMODE_STR(World) ((World) == nullptr ? TEXT("NoWorld") : \
	((World)->GetNetMode() == NM_DedicatedServer ? TEXT("DedicatedServer") : \
	((World)->GetNetMode() == NM_Client ? TEXT("Client") : \
	((World)->GetNetMode() == NM_ListenServer ? TEXT("ListenServer") : TEXT("Standalone")))))
