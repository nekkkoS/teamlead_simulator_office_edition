// Fill out your copyright notice in the Description page of Project Settings.


#include "InboxCardWidget.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/Task/Task.h"
#include "teamlead_simulator/Core/Teammate/Teammate.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/AppWidgets/TaskManager/FixBugsFromProductionWidget/FixBugsFromProductionWidget.h"
#include "teamlead_simulator/UI/AppWidgets/TaskManager/ReviewTeammateWidget/ReviewTeammateWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UInboxCardWidget::SetTask(UTask* Task)
{
	if (!Task)
		return;
	
	TaskForThisWidget = Task;
	if (TaskForThisWidget && TaskNameText)
	{
		FText AuthorName = FText::FromString(TEXT("Вы"));
		if (TaskForThisWidget->GetResponsibleProgrammer())
			AuthorName = FText::FromString(TaskForThisWidget->GetResponsibleProgrammer()->GetTeammateName());
		const FText TimeText = FText::FromString(TaskForThisWidget->GetTimeWhenTaskSubmitInReview());
		const FText ResultText = FText::Format(FText::FromString("{0} | {1}"),AuthorName,TimeText);
		AuthorNameAndMessageTimeText->SetText(ResultText);
		TaskNameText->SetText(FText::FromString(TaskForThisWidget->GetTaskName()));
	}

	if (TaskForThisWidget->GetIsReturningFromProduction())
	{
		const int32 BugCount = TaskForThisWidget->GetUndiscoveredBugsCount();
		const int32 HoursLeft = TaskForThisWidget->GetHoursToFixBugsOnProduction();
		const FString StatusString = FString::Printf(
			TEXT("Крит. ошибки: %d, Заметят через: %d ч."), BugCount, HoursLeft
			);
		TaskStatusText->SetText(FText::FromString(StatusString));
		TaskStatusText->SetColorAndOpacity(FSlateColor(FColor::Red));
	}
}

UInboxCardWidget::UInboxCardWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UReviewTeammateWidget> WBP_ReviewTeammate(
		TEXT("/Game/UI/ContextMenus/TaskManager/WBP_ReviewTeammate")
	);
	check(WBP_ReviewTeammate.Succeeded());
	if (WBP_ReviewTeammate.Succeeded())
		ReviewTeammateWidgetClass = WBP_ReviewTeammate.Class;

	static ConstructorHelpers::FClassFinder<UFixBugsFromProductionWidget> WBP_FixBugsFromProduction(
		TEXT("/Game/UI/ContextMenus/TaskManager/WBP_FixBugsFromProduction")
	);
	check(WBP_FixBugsFromProduction.Succeeded());
	if (WBP_FixBugsFromProduction.Succeeded())
		FixBugsFromProductionClass = WBP_FixBugsFromProduction.Class;
}

void UInboxCardWidget::NativeConstruct()
{
	Super::NativeConstruct();
	MainButton->OnClicked.AddDynamic(this, &UInboxCardWidget::MainBtnClicked);
}

void UInboxCardWidget::NativeDestruct()
{
	MainButton->OnClicked.RemoveDynamic(this, &UInboxCardWidget::MainBtnClicked);
	Super::NativeDestruct();
}

void UInboxCardWidget::MainBtnClicked()
{
	if (!ReviewTeammateWidgetClass)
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

	double MouseX, MouseY;
	if (!UWidgetLayoutLibrary::GetMousePositionScaledByDPI(PC, MouseX, MouseY))
		return;
	const FVector2D MousePos(MouseX, MouseY);

	if (!TaskForThisWidget->GetIsReturningFromProduction())
	{
		UReviewTeammateWidget* ReviewTeammateWgt = CreateWidget<UReviewTeammateWidget>(
		this, ReviewTeammateWidgetClass);
		if (!ReviewTeammateWgt)
			return;
	
		check(TaskForThisWidget != nullptr);
		ReviewTeammateWgt->Init(TaskForThisWidget, this);
		ReviewTeammateWgt->AddToViewport();
		const FVector2D Offset(5.f, -255.f);
		ReviewTeammateWgt->SetPositionInViewport(MousePos + Offset, false);
	}
	else
	{
		UFixBugsFromProductionWidget* FixBugsFromProduction = CreateWidget<UFixBugsFromProductionWidget>(
		this, FixBugsFromProductionClass);
		if (!FixBugsFromProduction)
			return;
	
		check(TaskForThisWidget != nullptr);
		FixBugsFromProduction->Init(TaskForThisWidget);
		FixBugsFromProduction->AddToViewport();
		const FVector2D Offset(5.f, -325.f);
		FixBugsFromProduction->SetPositionInViewport(MousePos + Offset, false);
	}
}
