// Fill out your copyright notice in the Description page of Project Settings.


#include "FixBugsFromProductionWidget.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/ProductionSubsystem/ProductionSubsystem.h"
#include "teamlead_simulator/Core/Task/Task.h"
#include "teamlead_simulator/Core/TaskManager/TaskManager.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/ActionFinishedWidget/ActionFinishedWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"
#include "teamlead_simulator/UI/HUD/OpenTaskManagerWidget/OpenTaskManagerWidget.h"

void UFixBugsFromProductionWidget::Init(UTask* Task)
{
	check(Task != nullptr);
	TaskForThisWidget = Task;
}

UFixBugsFromProductionWidget::UFixBugsFromProductionWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UActionFinishedWidget> WBP_ActionFinished(
		TEXT("/Game/UI/WBP_ActionFinished")
	);
	if (WBP_ActionFinished.Succeeded())
		ActionFinishedWidgetClass = WBP_ActionFinished.Class;
	check(ActionFinishedWidgetClass)
}

void UFixBugsFromProductionWidget::NativeConstruct()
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

	FixBugsBtn->OnClicked.AddDynamic(this, &UFixBugsFromProductionWidget::FixBugBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UFixBugsFromProductionWidget::HandleBackgroundBtnClickedFromHUD);
}

void UFixBugsFromProductionWidget::NativeDestruct()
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

	FixBugsBtn->OnClicked.RemoveDynamic(this, &UFixBugsFromProductionWidget::FixBugBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.RemoveDynamic(this, &UFixBugsFromProductionWidget::HandleBackgroundBtnClickedFromHUD);
	
	Super::NativeDestruct();
}

void UFixBugsFromProductionWidget::FixBugBtnClicked()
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
	
	TaskForThisWidget->DecrementUndiscoveredBugsCount();
	if (TaskForThisWidget->GetUndiscoveredBugsCount() <= 0)
	{
		UProductionSubsystem* ProductionSubsystem = GetGameInstance()->GetSubsystem<UProductionSubsystem>();
		check(ProductionSubsystem);
		ProductionSubsystem->SendTaskToProduction(TaskForThisWidget);

		ShowActionFinishedWidget();

		const UTaskManager* TaskManager = GetGameInstance()->GetSubsystem<UTaskManager>();
		check(TaskManager);
		const TArray<UTask*> TasksForReview = TaskManager->GetTasksByStatus(ETaskStatus::InReview);
		if (TasksForReview.Num() <= 0)
			HUDWidget->WBP_OpenTaskManager->SetReminderVisible(false);

		UTimeManager* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
		check(TimeManager)
		TimeManager->AdvanceTime(1);
		RemoveFromParent();
		return;
	}

	UTimeManager* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager)
	TimeManager->AdvanceTime(1);

	HUDWidget->BlurOff();
	RemoveFromParent();
}

void UFixBugsFromProductionWidget::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}

void UFixBugsFromProductionWidget::ShowActionFinishedWidget() const
{
	UActionFinishedWidget* ActionFinishedWgt = CreateWidget<UActionFinishedWidget>(
		GetWorld(), ActionFinishedWidgetClass);
	if (!ActionFinishedWgt)
	{
		UE_LOG(LogTemp, Error, TEXT("ActionFinishedWgt was not create"));
		return;
	}

	TArray<FText> ActionFinishedTexts = {
		FText::FromString(TEXT("Похоже что все проблемы в тикете были исправлены, пользователи подтвердили отсутствие дефектов, можно расслабиться.")),
		/*FText::FromString(TEXT("Все дефекты исправлены, QA подтвердил — галочка поставлена, можно отдыхать.")),
		FText::FromString(TEXT("Пользователи не нашли проблем, тикет считается успешно завершённым.")),
		FText::FromString(TEXT("Все ошибки устранены, QA дал добро — время для мини-праздника."))*/
	};

	const int32 RandomIndex = FMath::RandRange(0, ActionFinishedTexts.Num() - 1);
	const FText ResultText = ActionFinishedTexts[RandomIndex];

	ActionFinishedWgt->SetActionFinishedText(ResultText);
	ActionFinishedWgt->SetOuterBorderColorGreen();
	ActionFinishedWgt->AddToViewport();
}
