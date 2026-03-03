// Fill out your copyright notice in the Description page of Project Settings.


#include "TLSimGameMode.h"

#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TLSimPlayerController/TLSimPlayerController.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"

ATLSimGameMode::ATLSimGameMode()
{
	HUDClass = ATLSimHUD::StaticClass();

	static ConstructorHelpers::FClassFinder<APlayerController> PlayerControllerBP(
		TEXT("/Game/MyPlayerController/BP_MyPlayerController")
	);
	if (PlayerControllerBP.Class != nullptr)
		PlayerControllerClass = PlayerControllerBP.Class;
}

void ATLSimGameMode::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	check(PC != nullptr);
	PC->bShowMouseCursor = true;
}
