// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "TLSimGameMode.generated.h"

/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API ATLSimGameMode : public AGameMode
{
	GENERATED_BODY()

protected:
	ATLSimGameMode();
	virtual void BeginPlay() override;
};
