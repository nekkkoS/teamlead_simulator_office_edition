// Fill out your copyright notice in the Description page of Project Settings.


#include "DaylykContextMenu.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/EventManagerSubSystem/EventManagerSubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/AppWidgets/Calendar/DaylykWidget/DaylykWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

UDaylykContextMenu::UDaylykContextMenu(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UDaylykWidget> WBP_Daylyk(
		TEXT("/Game/UI/AppWidgets/Calendar/WBP_Daylyk")
	);
	if (WBP_Daylyk.Succeeded())
		DaylykWidgetClass = WBP_Daylyk.Class;
}

void UDaylykContextMenu::NativeConstruct()
{
	Super::NativeConstruct();
	

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	ConnectToDaylykBtn->OnClicked.AddDynamic(this, &UDaylykContextMenu::ConnectToDaylykBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UDaylykContextMenu::HandleBackgroundBtnClickedFromHUD);
}

void UDaylykContextMenu::NativeDestruct()
{
	ConnectToDaylykBtn->OnClicked.RemoveDynamic(this, &UDaylykContextMenu::ConnectToDaylykBtnClicked);
	
	Super::NativeDestruct();
}

void UDaylykContextMenu::ConnectToDaylykBtnClicked()
{
	ShowDaylykWidget();

	if (UEventManagerSubsystem* EventManager = GetGameInstance()->GetSubsystem<UEventManagerSubsystem>())
		EventManager->SetTrueAttendDaylyk();
	
	if (UTimeManager* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>())
		TimeManager->AdvanceTime(1);

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
	{
		UE_LOG(LogTemp, Error, TEXT("Can't get PC in UDaylykContextMenu::ConnectToDaylykBtnClicked"));
		return;
	}

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
	{
		UE_LOG(LogTemp, Error, TEXT("Can't get HUD in UDaylykContextMenu::ConnectToDaylykBtnClicked"));
		return;
	}

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
	{
		UE_LOG(LogTemp, Error, TEXT("Can't get HUDWidget in UDaylykContextMenu::ConnectToDaylykBtnClicked"));
		return;
	}

	HUDWidget->ToggleWidget(nullptr);

	RemoveFromParent();
}

void UDaylykContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}

void UDaylykContextMenu::ShowDaylykWidget() const
{
	if (!DaylykWidgetClass)
	{
		UE_LOG(LogTemp, Error, TEXT("DaylykWidgetClass is not set"));
		return;
	}

	UDaylykWidget* DaylykWgt = CreateWidget<UDaylykWidget>(GetWorld(), DaylykWidgetClass);
	if (!DaylykWgt)
	{
		UE_LOG(LogTemp, Error, TEXT("DaylykWgt was not create"));
		return;
	}

	DaylykWgt->AddToViewport();
}
