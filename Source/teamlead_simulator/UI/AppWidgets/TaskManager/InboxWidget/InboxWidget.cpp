// Fill out your copyright notice in the Description page of Project Settings.


#include "InboxWidget.h"

#include "Components/ScrollBox.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/Task/Task.h"
#include "teamlead_simulator/Core/TaskManager/TaskManager.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/AppWidgets/TaskManager/InboxCardWidget/InboxCardWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"
#include "teamlead_simulator/UI/HUD/OpenTaskManagerWidget/OpenTaskManagerWidget.h"

UInboxWidget::UInboxWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UInboxCardWidget> WBP_InboxCard(
		TEXT("/Game/UI/AppWidgets/TaskManager/WBP_InboxCardWidget")
	);

	checkf(WBP_InboxCard.Succeeded(), TEXT("Failed to find WBP_InboxCard at /Game/UI/AppWidgets/TaskManager/WBP_InboxCardWidget"));
	if (WBP_InboxCard.Succeeded())
		InboxCardWidgetClass = WBP_InboxCard.Class;
}

void UInboxWidget::NativeConstruct()
{
	Super::NativeConstruct();

	TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager)
	TimeManager->OnTimeChanged.AddDynamic(this, &UInboxWidget::OnTimeChanged);

	TaskManager = GetGameInstance()->GetSubsystem<UTaskManager>();
	check(TaskManager)
	
	UpdateInboxMessagesScrollBox();
}

void UInboxWidget::NativeDestruct()
{
	if (TimeManager)
		TimeManager->OnTimeChanged.RemoveDynamic(this, &UInboxWidget::OnTimeChanged);
	
	for (UInboxCardWidget* RowWidget : InboxCardWidgets)
	{
		if (RowWidget)
			RowWidget->RemoveFromParent();
	}
	InboxCardWidgets.Empty();

	
	Super::NativeDestruct();
}

void UInboxWidget::UpdateInboxMessagesScrollBox()
{
	InboxMessagesScrollBox->ClearChildren();
	InboxCardWidgets.Empty();

	const TArray<UTask*>& TasksForReview = TaskManager->GetTasksByStatus(ETaskStatus::InReview);
	for (UTask* Task : TasksForReview)
	{
		if (!Task)
			continue;

		UInboxCardWidget* InboxCardWidget = CreateWidget<UInboxCardWidget>(this, InboxCardWidgetClass);
		if (!InboxCardWidget)
			continue;
		
		InboxCardWidget->SetTask(Task);

		InboxMessagesScrollBox->AddChild(InboxCardWidget);
		InboxCardWidgets.Add(InboxCardWidget);
		
		SetVisibleTaskManagerWidgetReminder();
	}
}

void UInboxWidget::OnTimeChanged()
{
	UpdateInboxMessagesScrollBox();
}

void UInboxWidget::SetVisibleTaskManagerWidgetReminder() const
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	HUDWidget->WBP_OpenTaskManager->SetReminderVisible(true);
}
