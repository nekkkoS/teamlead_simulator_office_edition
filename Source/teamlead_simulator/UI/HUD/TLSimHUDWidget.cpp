// Fill out your copyright notice in the Description page of Project Settings.


#include "TLSimHUDWidget.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/BackgroundBlur.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Kismet/GameplayStatics.h"
#include "OpenCalendarWidget/OpenCalendarWidget.h"
#include "OpenChatWidget/OpenChatWidget.h"
#include "OpenTaskManagerWidget/OpenTaskManagerWidget.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/AppWidgets/AppWidgetBase/AppWidgetBase.h"
#include "teamlead_simulator/UI/AppWidgets/Chat/ChatWidget/ChatWidget.h"
#include "teamlead_simulator/UI/AppWidgets/TaskManager/TableWidget/TableWidget.h"
#include "teamlead_simulator/UI/AppWidgets/TaskManager/TaskManagerWidget/TaskManagerWidget.h"
#include "teamlead_simulator/UI/ContextMenus/FinishJob/FinishJobContextMenu.h"
#include "teamlead_simulator/UI/WeekendReminderWidget/WeekendReminderWidget.h"
#include "teamlead_simulator/UI/WorkDayReminderWidget/WorkDayReminderWidget.h"

UTLSimHUDWidget::UTLSimHUDWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UFinishJobContextMenu> WBP_FinishJobContextMenu(
		TEXT("/Game/UI/ContextMenus/WBP_FinishJobContextMenu")
	);
	if (WBP_FinishJobContextMenu.Succeeded())
		FinishJobContextMenuClass = WBP_FinishJobContextMenu.Class;
}

void UTLSimHUDWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	TaskManager->SetVisibility(ESlateVisibility::Collapsed);
	Calendar->SetVisibility(ESlateVisibility::Collapsed);
	Chat->SetVisibility(ESlateVisibility::Collapsed);
	CodeEditor->SetVisibility(ESlateVisibility::Collapsed);
	Browser->SetVisibility(ESlateVisibility::Collapsed);
	Instruction->SetVisibility(ESlateVisibility::Collapsed);
	WorkDayReminder->SetVisibility(ESlateVisibility::Collapsed);

	BackGroundBtn->SetVisibility(ESlateVisibility::Collapsed);
	BackGroundBtn->SetIsEnabled(false);
	
	WBP_OpenTaskManager->MainBtn->OnClicked.AddDynamic(this, &UTLSimHUDWidget::OnTaskManagerClicked);
	WBP_OpenCalendar->MainBtn->OnClicked.AddDynamic(this, &UTLSimHUDWidget::OnCalendarClicked);
	WBP_OpenChat->MainBtn->OnClicked.AddDynamic(this, &UTLSimHUDWidget::OnChatClicked);
	CodeEditorBtn->OnClicked.AddDynamic(this, &UTLSimHUDWidget::OnCodeEditorClicked);
	BrowserBtn->OnClicked.AddDynamic(this, &UTLSimHUDWidget::OnBrowserClicked);
	InstructionBtn->OnClicked.AddDynamic(this, &UTLSimHUDWidget::OnInstructionClicked);
	BackGroundBtn->OnClicked.AddDynamic(this, &UTLSimHUDWidget::OnBackGroundBtnClicked);
}

void UTLSimHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager);
	TimeManager->OnTimeChanged.AddDynamic(this, &UTLSimHUDWidget::OnTimeChanged);

	if (FinishJobBtn)
		FinishJobBtn->OnClicked.AddDynamic(this, &UTLSimHUDWidget::OnFinishJobBtnClicked);
}

void UTLSimHUDWidget::NativeDestruct()
{
	if (TimeManager)
		TimeManager->OnTimeChanged.RemoveDynamic(this, &UTLSimHUDWidget::OnTimeChanged);

	if (FinishJobBtn)
		FinishJobBtn->OnClicked.RemoveDynamic(this, &UTLSimHUDWidget::OnFinishJobBtnClicked);
	
	Super::NativeDestruct();
}

void UTLSimHUDWidget::BlurOn()
{
	BGBlur->SetVisibility(ESlateVisibility::Visible);
	BackGroundBtn->SetVisibility(ESlateVisibility::Visible);
	BackGroundBtn->SetIsEnabled(true);
}

void UTLSimHUDWidget::BlurOff()
{
	BGBlur->SetVisibility(ESlateVisibility::Hidden);
	BackGroundBtn->SetVisibility(ESlateVisibility::Collapsed);
	BackGroundBtn->SetIsEnabled(false);
}

void UTLSimHUDWidget::OnTaskManagerClicked()
{
	ToggleWidget(TaskManager);
}

void UTLSimHUDWidget::OnCalendarClicked()
{
	ToggleWidget(Calendar);
}

void UTLSimHUDWidget::OnChatClicked()
{
	ToggleWidget(Chat);
}

void UTLSimHUDWidget::OnCodeEditorClicked()
{
	ToggleWidget(CodeEditor);
}

void UTLSimHUDWidget::OnBrowserClicked()
{
	ToggleWidget(Browser);
}

void UTLSimHUDWidget::OnInstructionClicked()
{
	ToggleWidget(Instruction);
}

void UTLSimHUDWidget::OnBackGroundBtnClicked()
{
	if (IsBlockClickOnBackGroundBtn)
		return;
	
	BlurOff();
	OnBackgroundBtnClicked.Broadcast();
}

void UTLSimHUDWidget::OnFinishJobBtnClicked()
{
	if (!FinishJobContextMenuClass)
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

	UFinishJobContextMenu* FinishJobContextMenuWidget = 
		CreateWidget<UFinishJobContextMenu>(GetWorld(), FinishJobContextMenuClass);
	if (!FinishJobContextMenuWidget)
		return;
	FinishJobContextMenuWidget->AddToViewport();

	double MouseX, MouseY;
	if (!UWidgetLayoutLibrary::GetMousePositionScaledByDPI(PC, MouseX, MouseY))
		return;
	const FVector2D MousePos(MouseX, MouseY);
	const FVector2D Offset(5.f, -65.f);
	FinishJobContextMenuWidget->SetPositionInViewport(MousePos + Offset, false);
}

void UTLSimHUDWidget::OnTimeChanged()
{
	UpdateDayNightVisual();
}

void UTLSimHUDWidget::UpdateDayNightVisual() const
{
	if (!BGNightImage)
		return;
	
	const int32 CurrentHour = TimeManager->GetCurrentHour();
	if (CurrentHour == 18)
		BGNightImage->SetVisibility(ESlateVisibility::Visible);
	else if (CurrentHour == 7 || CurrentHour == 10)  // Всегда в 7, при рессет подсистем время устанавливается в 10
		BGNightImage->SetVisibility(ESlateVisibility::Hidden);
}

void UTLSimHUDWidget::ToggleWidget(UAppWidgetBase* TargetWidget)
{
	// Если TargetWidget == nullptr, просто скрываем активный виджет
	if (!TargetWidget)
	{
		if (ActiveAppWidget)
		{
			ActiveAppWidget->SetVisibility(ESlateVisibility::Collapsed);
			ActiveAppWidget = nullptr;
		}
		return;
	}

	// Если нажали на уже активный виджет — скрываем его
	if (ActiveAppWidget && ActiveAppWidget == TargetWidget)
	{
		ActiveAppWidget->SetVisibility(ESlateVisibility::Collapsed);
		ActiveAppWidget = nullptr;
		return;
	}

	// Скрываем предыдущий активный виджет
	if (ActiveAppWidget)
	{
		ActiveAppWidget->SetVisibility(ESlateVisibility::Collapsed);
	}

	// Показываем новый виджет
	TargetWidget->SetVisibility(ESlateVisibility::Visible);
	ActiveAppWidget = TargetWidget;
}

UTableWidget* UTLSimHUDWidget::GetTaskManagerTasksSectionWidget() const
{
	UTaskManagerWidget* CastedTaskManager = Cast<UTaskManagerWidget>(TaskManager);
	if (!CastedTaskManager)
		return nullptr;

	return CastedTaskManager->GetTasksSectionWidget();
}

void UTLSimHUDWidget::ShowNewDayReminder()
{
	if (!TimeManager || IsBlockShowNewDayReminder)
		return;

	BlockClickOnBackGroundBtn();
	
	if (TimeManager->IsWeekend())
		WeekendReminder->SetVisibility(ESlateVisibility::Visible);
	else
		WorkDayReminder->SetVisibility(ESlateVisibility::Visible);
}

void UTLSimHUDWidget::PlayFinishWorkDayTutorial()
{
	if (!TutorialArrowImg || !FinishWorkDayTutorialAnim)
		return;

	TutorialArrowImg->SetVisibility(ESlateVisibility::Visible);
	if (!IsAnimationPlaying(FinishWorkDayTutorialAnim))
		PlayAnimation(FinishWorkDayTutorialAnim, 0.0f, 0);
}

void UTLSimHUDWidget::StopFinishWorkDayTutorial()
{
	if (!TutorialArrowImg || !FinishWorkDayTutorialAnim)
		return;

	TutorialArrowImg->SetVisibility(ESlateVisibility::Collapsed);
	StopAnimation(FinishWorkDayTutorialAnim);
}
