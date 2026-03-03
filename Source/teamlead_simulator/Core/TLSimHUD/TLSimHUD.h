// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "TLSimHUD.generated.h"

class UTLSimHUDWidget;

/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API ATLSimHUD : public AHUD
{
	GENERATED_BODY()

public:
	ATLSimHUD();
	virtual void BeginPlay() override;
	UTLSimHUDWidget* GetHUDWidget();

private:

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UTLSimHUDWidget> HUDWidgetClass;

	UPROPERTY()
	UTLSimHUDWidget* HUDWidget;
};
