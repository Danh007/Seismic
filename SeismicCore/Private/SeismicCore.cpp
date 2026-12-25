#include "SeismicCore.h"
#include "Modules/ModuleManager.h"

#include "Log/Log.h"

void FSeismicCore::StartupModule()
{
	UE_LOG(LogSeismicCore, Log, TEXT("SeismicCore module starting up"));
}

void FSeismicCore::ShutdownModule()
{
	UE_LOG(LogSeismicCore, Log, TEXT("SeismicCore module shutting down"));
}

IMPLEMENT_PRIMARY_GAME_MODULE(FSeismicCore, SeismicCore, "SeismicCore");
