// Fill out your copyright notice in the Description page of Project Settings.


#include "CalendarWidget.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "CurrentTimeMarker/CurrentTimeMarker.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "InteractiveButtons/Interview/InterviewBtnWgt.h"
#include "InteractiveButtons/KnowledgeSharing/KnowledgeSharingBtnWgt.h"
#include "InteractiveButtons/Lunch/LunchBtnWgt.h"
#include "InteractiveButtons/OneOnOne/OneOnOneBtnWgt.h"
#include "InteractiveButtons/TeamLeadSync/TeamLeadSyncBtnWgt.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/AppWidgets/Calendar/InteractiveButtons/Daylyk/DaylykBtnWgt.h"
#include "teamlead_simulator/UI/ContextMenus/Calendar/Daylyk/DaylykContextMenu.h"
#include "teamlead_simulator/UI/ContextMenus/Calendar/Interview/InterviewContextMenu.h"
#include "teamlead_simulator/UI/ContextMenus/Calendar/KnowledgeSharing/KnowledgeSharingContextMenu.h"
#include "teamlead_simulator/UI/ContextMenus/Calendar/Lunch/LunchContextMenu.h"
#include "teamlead_simulator/UI/ContextMenus/Calendar/OneOnOne/OneOnOneContextMenu.h"
#include "teamlead_simulator/UI/ContextMenus/Calendar/StillEarly/StillEarlyContextMenu.h"
#include "teamlead_simulator/UI/ContextMenus/Calendar/TeamLeadSync/TeamLeadSyncContextMenu.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

UCalendarWidget::UCalendarWidget(const FObjectInitializer& ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UDaylykContextMenu> WBP_DaylykContextMenu(
		TEXT("/Game/UI/ContextMenus/Calendar/WBP_DaylykContextMenu")
	);
	if (WBP_DaylykContextMenu.Succeeded())
		DaylykContextMenuClass = WBP_DaylykContextMenu.Class;
	
	static ConstructorHelpers::FClassFinder<UInterviewContextMenu> WBP_InterviewContextMenu(
		TEXT("/Game/UI/ContextMenus/Calendar/WBP_InterviewContextMenu")
	);
	if (WBP_InterviewContextMenu.Succeeded())
		InterviewContextMenuClass = WBP_InterviewContextMenu.Class;

	static ConstructorHelpers::FClassFinder<UKnowledgeSharingContextMenu> WBP_KnowledgeSharingContextMenu(
		TEXT("/Game/UI/ContextMenus/Calendar/WBP_KnowledgeSharingContextMenu")
	);
	if (WBP_KnowledgeSharingContextMenu.Succeeded())
		KnowledgeSharingContextMenuClass = WBP_KnowledgeSharingContextMenu.Class;
	
	static ConstructorHelpers::FClassFinder<ULunchContextMenu> WBP_LunchContextMenu(
		TEXT("/Game/UI/ContextMenus/Calendar/WBP_LunchContextMenu")
	);
	if (WBP_LunchContextMenu.Succeeded())
		LunchContextMenuClass = WBP_LunchContextMenu.Class;
	
	static ConstructorHelpers::FClassFinder<UOneOnOneContextMenu> WBP_OneOnOneContextMenu(
		TEXT("/Game/UI/ContextMenus/Calendar/WBP_OneOnOneContextMenu")
	);
	if (WBP_OneOnOneContextMenu.Succeeded())
		OneOnOneContextMenuClass = WBP_OneOnOneContextMenu.Class;
	
	static ConstructorHelpers::FClassFinder<UTeamLeadSyncContextMenu> WBP_TeamLeadSyncContextMenu(
		TEXT("/Game/UI/ContextMenus/Calendar/WBP_TeamLeadSyncContextMenu")
	);
	if (WBP_TeamLeadSyncContextMenu.Succeeded())
		TeamLeadSyncContextMenuClass = WBP_TeamLeadSyncContextMenu.Class;

	static ConstructorHelpers::FClassFinder<UStillEarlyContextMenu> WBP_StillEarlyContextMenu(
		TEXT("/Game/UI/ContextMenus/Calendar/WBP_StillEarlyContextMenu")
	);
	if (WBP_StillEarlyContextMenu.Succeeded())
		StillEarlyContextMenuClass = WBP_StillEarlyContextMenu.Class;
}

void UCalendarWidget::NativeConstruct()
{
	Super::NativeConstruct();

	TimeSubsystem = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeSubsystem != nullptr);

	if (TimeSubsystem)
	{
		TimeSubsystem->OnTimeChanged.AddDynamic(this, &UCalendarWidget::OnTimeChanged);
		TimeSubsystem->OnDayOfWeekChanged.AddDynamic(this, &UCalendarWidget::OnDayOfWeekChanged);
	}

	DailykBtnWgt->MainBtn->OnClicked.AddDynamic(this, &UCalendarWidget::OnDailykBtnClicked);
	InterviewBtnWgt->MainBtn->OnClicked.AddDynamic(this, &UCalendarWidget::OnInterviewBtnClicked);
	KnowledgeSharingBtnWgt->MainBtn->OnClicked.AddDynamic(this, &UCalendarWidget::OnKnowledgeSharingBtnClicked);
	LunchBtnWgt->MainBtn->OnClicked.AddDynamic(this, &UCalendarWidget::OnLunchBtnClicked);
	OneOnOneSyncBtnWgt->MainBtn->OnClicked.AddDynamic(this, &UCalendarWidget::OnOneOnOneBtnClicked);
	TeamLeadSyncBtnWgt->MainBtn->OnClicked.AddDynamic(this, &UCalendarWidget::OnTeamLeadSyncBtnClicked);
}

void UCalendarWidget::NativeDestruct()
{
	if (TimeSubsystem)
	{
		TimeSubsystem->OnTimeChanged.RemoveDynamic(this, &UCalendarWidget::OnTimeChanged);
		TimeSubsystem->OnDayOfWeekChanged.RemoveDynamic(this, &UCalendarWidget::OnDayOfWeekChanged);
	}
	
	Super::NativeDestruct();
}

void UCalendarWidget::OnTimeChanged()
{
	UpdateCurrentTimeMarker();
	UpdateInteractiveButtonsDisable();
}

void UCalendarWidget::OnDayOfWeekChanged()
{
	UpdateVisibilityInteractiveButtons();
	TurnOnInteractiveButtonsDisable();
}

void UCalendarWidget::OnDailykBtnClicked()
{
	if (!GetWorld() || !DaylykContextMenuClass)
		return;

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	HUDWidget->BlurOn();
	
	TSubclassOf<UUserWidget> ContextMenuWidgetClass = nullptr;
	const int32 CurrentHour = TimeSubsystem->GetCurrentHour();
	if (CurrentHour == 10)  // Дейлик всегда в 10
	{
		ContextMenuWidgetClass = DaylykContextMenuClass;
	}
	else if (CurrentHour < 10)
	{
		ContextMenuWidgetClass = StillEarlyContextMenuClass;
	}

	if (!ContextMenuWidgetClass)
		return;

	UUserWidget* ContextMenu = CreateWidget<UUserWidget>(GetWorld(), ContextMenuWidgetClass);
	if (!ContextMenu)
		return;

	double MouseX, MouseY;
	if (!UWidgetLayoutLibrary::GetMousePositionScaledByDPI(PC, MouseX, MouseY))
		return;
	const FVector2D MousePos(MouseX, MouseY);
	FVector2D Offset(-255.f, -255.f);
	ContextMenu->AddToViewport();
	ContextMenu->SetPositionInViewport(MousePos + Offset, false);
}

void UCalendarWidget::OnInterviewBtnClicked()
{
	if (!GetWorld() || !InterviewContextMenuClass)
		return;

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	HUDWidget->BlurOn();
	
	TSubclassOf<UUserWidget> ContextMenuWidgetClass = nullptr;
	const int32 CurrentHour = TimeSubsystem->GetCurrentHour();
	if (CurrentHour == 16)  // Собес всегда в 16
	{
		ContextMenuWidgetClass = InterviewContextMenuClass;
	}
	else if (CurrentHour < 16)
	{
		ContextMenuWidgetClass = StillEarlyContextMenuClass;
	}
	// Можно добавить виджет если, например пытаемся на встречу с 16 до 18 зайти в 17.

	if (!ContextMenuWidgetClass)
		return;

	UUserWidget* ContextMenu = CreateWidget<UUserWidget>(GetWorld(), ContextMenuWidgetClass);
	if (!ContextMenu)
		return;

	double MouseX, MouseY;
	if (!UWidgetLayoutLibrary::GetMousePositionScaledByDPI(PC, MouseX, MouseY))
		return;
	const FVector2D MousePos(MouseX, MouseY);
	FVector2D Offset(-255.f, -255.f);
	ContextMenu->AddToViewport();
	ContextMenu->SetPositionInViewport(MousePos + Offset, false);
}

void UCalendarWidget::OnKnowledgeSharingBtnClicked()
{
	if (!GetWorld() || !KnowledgeSharingContextMenuClass)
		return;

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	HUDWidget->BlurOn();
	
	TSubclassOf<UUserWidget> ContextMenuWidgetClass = nullptr;
	const int32 CurrentHour = TimeSubsystem->GetCurrentHour();
	if (CurrentHour == 16)  // Обучение всегда в 16
	{
		ContextMenuWidgetClass = KnowledgeSharingContextMenuClass;
	}
	else if (CurrentHour < 16)
	{
		ContextMenuWidgetClass = StillEarlyContextMenuClass;
	}

	if (!ContextMenuWidgetClass)
		return;

	UUserWidget* ContextMenu = CreateWidget<UUserWidget>(GetWorld(), ContextMenuWidgetClass);
	if (!ContextMenu)
		return;

	double MouseX, MouseY;
	if (!UWidgetLayoutLibrary::GetMousePositionScaledByDPI(PC, MouseX, MouseY))
		return;
	const FVector2D MousePos(MouseX, MouseY);
	FVector2D Offset(-255.f, -255.f);
	ContextMenu->AddToViewport();
	ContextMenu->SetPositionInViewport(MousePos + Offset, false);
}

void UCalendarWidget::OnLunchBtnClicked()
{
	if (!GetWorld() || !LunchContextMenuClass)
		return;

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	HUDWidget->BlurOn();
	
	TSubclassOf<UUserWidget> ContextMenuWidgetClass = nullptr;
	const int32 CurrentHour = TimeSubsystem->GetCurrentHour();
	if (CurrentHour == 13)  // Обед всегда в 13
	{
		ContextMenuWidgetClass = LunchContextMenuClass;
	}
	else if (CurrentHour < 13)
	{
		ContextMenuWidgetClass = StillEarlyContextMenuClass;
	}

	if (!ContextMenuWidgetClass)
		return;

	UUserWidget* ContextMenu = CreateWidget<UUserWidget>(GetWorld(), ContextMenuWidgetClass);
	if (!ContextMenu)
		return;

	double MouseX, MouseY;
	if (!UWidgetLayoutLibrary::GetMousePositionScaledByDPI(PC, MouseX, MouseY))
		return;
	const FVector2D MousePos(MouseX, MouseY);
	const FVector2D Offset(-255.f, -255.f);
	ContextMenu->AddToViewport();
	ContextMenu->SetPositionInViewport(MousePos + Offset, false);
}

void UCalendarWidget::OnOneOnOneBtnClicked()
{
	if (!GetWorld() || !OneOnOneContextMenuClass)
		return;

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	HUDWidget->BlurOn();
	
	TSubclassOf<UUserWidget> ContextMenuWidgetClass = nullptr;
	const int32 CurrentHour = TimeSubsystem->GetCurrentHour();
	if (CurrentHour == 14)  // Созвоны всегда в 14
	{
		ContextMenuWidgetClass = OneOnOneContextMenuClass;
	}
	else if (CurrentHour < 14)
	{
		ContextMenuWidgetClass = StillEarlyContextMenuClass;
	}

	if (!ContextMenuWidgetClass)
		return;

	UUserWidget* ContextMenu = CreateWidget<UUserWidget>(GetWorld(), ContextMenuWidgetClass);
	if (!ContextMenu)
		return;

	double MouseX, MouseY;
	if (!UWidgetLayoutLibrary::GetMousePositionScaledByDPI(PC, MouseX, MouseY))
		return;
	const FVector2D MousePos(MouseX, MouseY);
	FVector2D Offset(-305.f, -305.f);
	ContextMenu->AddToViewport();
	ContextMenu->SetPositionInViewport(MousePos + Offset, false);
}

void UCalendarWidget::OnTeamLeadSyncBtnClicked()
{
	if (!GetWorld() || !TeamLeadSyncContextMenuClass)
		return;

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	HUDWidget->BlurOn();
	
	TSubclassOf<UUserWidget> ContextMenuWidgetClass = nullptr;
	const int32 CurrentHour = TimeSubsystem->GetCurrentHour();
	if (CurrentHour == 14)  // Планёрка всегда в 14
	{
		ContextMenuWidgetClass = TeamLeadSyncContextMenuClass;
	}
	else if (CurrentHour < 14)
	{
		ContextMenuWidgetClass = StillEarlyContextMenuClass;
	}

	if (!ContextMenuWidgetClass)
		return;

	UUserWidget* ContextMenu = CreateWidget<UUserWidget>(GetWorld(), ContextMenuWidgetClass);
	if (!ContextMenu)
		return;

	double MouseX, MouseY;
	if (!UWidgetLayoutLibrary::GetMousePositionScaledByDPI(PC, MouseX, MouseY))
		return;
	const FVector2D MousePos(MouseX, MouseY);
	const FVector2D Offset(-255.f, -255.f);
	ContextMenu->AddToViewport();
	ContextMenu->SetPositionInViewport(MousePos + Offset, false);
}

void UCalendarWidget::UpdateCurrentTimeMarker()
{
	if (!TimeSubsystem)
		return;
	
	TimeMarker10->SetVisibility(ESlateVisibility::Hidden);
	TimeMarker11->SetVisibility(ESlateVisibility::Hidden);
	TimeMarker12->SetVisibility(ESlateVisibility::Hidden);
	TimeMarker13->SetVisibility(ESlateVisibility::Hidden);
	TimeMarker14->SetVisibility(ESlateVisibility::Hidden);
	TimeMarker15->SetVisibility(ESlateVisibility::Hidden);
	TimeMarker16->SetVisibility(ESlateVisibility::Hidden);
	TimeMarker17->SetVisibility(ESlateVisibility::Hidden);
	TimeMarker18->SetVisibility(ESlateVisibility::Hidden);
	
	switch (const int32 CurrentHour = TimeSubsystem->GetCurrentHour())
	{
	case 10: TimeMarker10->SetVisibility(ESlateVisibility::Visible); break;
	case 11: TimeMarker11->SetVisibility(ESlateVisibility::Visible); break;
	case 12: TimeMarker12->SetVisibility(ESlateVisibility::Visible); break;
	case 13: TimeMarker13->SetVisibility(ESlateVisibility::Visible); break;
	case 14: TimeMarker14->SetVisibility(ESlateVisibility::Visible); break;
	case 15: TimeMarker15->SetVisibility(ESlateVisibility::Visible); break;
	case 16: TimeMarker16->SetVisibility(ESlateVisibility::Visible); break;
	case 17: TimeMarker17->SetVisibility(ESlateVisibility::Visible); break;
	case 18: TimeMarker18->SetVisibility(ESlateVisibility::Visible); break;
	default: break;
	}
}

void UCalendarWidget::UpdateVisibilityInteractiveButtons()
{
	if (!TimeSubsystem)
		return;

	DailykBtnWgt->SetVisibility(ESlateVisibility::Hidden);
	InterviewBtnWgt->SetVisibility(ESlateVisibility::Hidden);
	KnowledgeSharingBtnWgt->SetVisibility(ESlateVisibility::Hidden);
	LunchBtnWgt->SetVisibility(ESlateVisibility::Hidden);
	OneOnOneSyncBtnWgt->SetVisibility(ESlateVisibility::Hidden);
	TeamLeadSyncBtnWgt->SetVisibility(ESlateVisibility::Hidden);

	switch (const EGameDayOfWeek CurrentDayOfWeek = TimeSubsystem->GetCurrentDayOfWeek())
	{
	case EGameDayOfWeek::Monday:
		DailykBtnWgt->SetVisibility(ESlateVisibility::Visible);
		LunchBtnWgt->SetVisibility(ESlateVisibility::Visible);
		OneOnOneSyncBtnWgt->SetVisibility(ESlateVisibility::Visible);
		break;
	case EGameDayOfWeek::Tuesday:
		DailykBtnWgt->SetVisibility(ESlateVisibility::Visible);
		LunchBtnWgt->SetVisibility(ESlateVisibility::Visible);
		TeamLeadSyncBtnWgt->SetVisibility(ESlateVisibility::Visible);
		break;
	case EGameDayOfWeek::Wednesday:
		DailykBtnWgt->SetVisibility(ESlateVisibility::Visible);
		LunchBtnWgt->SetVisibility(ESlateVisibility::Visible);
		OneOnOneSyncBtnWgt->SetVisibility(ESlateVisibility::Visible);
		InterviewBtnWgt->SetVisibility(ESlateVisibility::Visible);
		break;
	case EGameDayOfWeek::Thursday:
		DailykBtnWgt->SetVisibility(ESlateVisibility::Visible);
		LunchBtnWgt->SetVisibility(ESlateVisibility::Visible);
		KnowledgeSharingBtnWgt->SetVisibility(ESlateVisibility::Visible);
		break;
	case EGameDayOfWeek::Friday:
		DailykBtnWgt->SetVisibility(ESlateVisibility::Visible);
		LunchBtnWgt->SetVisibility(ESlateVisibility::Visible);
		OneOnOneSyncBtnWgt->SetVisibility(ESlateVisibility::Visible);
		break;
	case EGameDayOfWeek::Saturday:
		LunchBtnWgt->SetVisibility(ESlateVisibility::Visible);
		break;
	case EGameDayOfWeek::Sunday:
		LunchBtnWgt->SetVisibility(ESlateVisibility::Visible);
		break;
		
	default: break;
	}
}

void UCalendarWidget::UpdateInteractiveButtonsDisable() const
{
	if (!TimeSubsystem)
		return;

	const int32 CurrentHour = TimeSubsystem->GetCurrentHour();

	auto DisableIf = [&](auto* BtnWgt, const int32 HourThreshold)
	{
		if (BtnWgt && CurrentHour > HourThreshold)
			BtnWgt->SetIsEnabled(false);
	};

	DisableIf(DailykBtnWgt, 10);
	DisableIf(LunchBtnWgt, 13);
	DisableIf(OneOnOneSyncBtnWgt, 14);
	DisableIf(TeamLeadSyncBtnWgt, 14);
	DisableIf(InterviewBtnWgt, 16);
	DisableIf(KnowledgeSharingBtnWgt, 16);
}

void UCalendarWidget::TurnOnInteractiveButtonsDisable() const
{
	DailykBtnWgt->SetIsEnabled(true);
	InterviewBtnWgt->SetIsEnabled(true);
	KnowledgeSharingBtnWgt->SetIsEnabled(true);
	LunchBtnWgt->SetIsEnabled(true);
	OneOnOneSyncBtnWgt->SetIsEnabled(true);
	TeamLeadSyncBtnWgt->SetIsEnabled(true);
}
