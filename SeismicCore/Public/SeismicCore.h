#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleInterface.h"

class FSeismicCore : public IModuleInterface
{
public:
	static inline FSeismicCore& Get()
	{
		return FModuleManager::LoadModuleChecked<FSeismicCore>("SeismicCore");
	}

	static inline bool IsAvailable()
	{
		return FModuleManager::Get().IsModuleLoaded("SeismicCore");
	}

	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
