// Fill out your copyright notice in the Description page of Project Settings.


#include "TableWidget.h"

#include "Components/ScrollBox.h"
#include "teamlead_simulator/Core/QASubsystem/QASubsystem.h"
#include "teamlead_simulator/Core/Task/Task.h"
#include "teamlead_simulator/Core/TaskManager/TaskManager.h"
#include "teamlead_simulator/Core/Teammate/Teammate.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/UI/AppWidgets/TaskManager/RowWidget/RowWidget.h"

void UTableWidget::UpdateTable()
{
	MainScrollBox->ClearChildren();
	RowWidgets.Empty();

	const TArray<UTask*>& AllTasks = TaskManager->GetAllTasks();
	for (UTask* Task : AllTasks)
	{
		if (!Task)
			continue;

		URowWidget* RowWidget = CreateWidget<URowWidget>(this, RowWidgetClass);
		if (!RowWidget)
			continue;

		RowWidget->AssigneeTask(Task);
		
		FString SkillsString;
		for (int32 i = 0; i < Task->RequiredSkills.Num(); i++)
		{
			const EProgrammerSkillName Skill = Task->RequiredSkills[i];
			const FString SkillName = StaticEnum<EProgrammerSkillName>()
				->GetDisplayNameTextByValue(static_cast<int64>(Skill)).ToString();

			SkillsString += FString::Printf(TEXT("[%s]"), *SkillName);
			if (i < Task->RequiredSkills.Num() - 1)
				SkillsString += TEXT(" ");
		}

		FString FullTitle = SkillsString.IsEmpty()
			? Task->GetTaskName()
			: FString::Printf(TEXT("%s %s"), *SkillsString, *Task->GetTaskName());

		FRowData RowData;
		RowData.Title = FullTitle;

		// Костыльно, но да пофиг пока что
		if (Task->GetStatus() == ETaskStatus::InDevelopment && Task->GetIsReturnedFromTesting())
			RowData.Status = FString(TEXT("Возврат"));
		else if (Task->GetStatus() == ETaskStatus::InReview && Task->GetIsReturningFromProduction())
			RowData.Status = FString(TEXT("Крит. ошибка"));
		else
			RowData.Status = Task->GetStatusString();

		
		if (Task->GetIsTeamLeadResponsible())
			RowData.Assignee = TEXT("Вы");
		else
			RowData.Assignee = Task->GetResponsibleProgrammer() ? Task->GetResponsibleProgrammer()->GetTeammateName() : TEXT("");
		
		// RowData.Estimate = FString::Printf(TEXT("%d h"), Task->GetEstimatedHours());
		RowData.Estimate = BuildEstimatedHoursString(Task);
		RowData.TimeSpent = FString::Printf(TEXT("%d h"), Task->GetTimeSpentHours());

		RowWidget->SetData(RowData);
		
		MainScrollBox->AddChild(RowWidget);
		RowWidgets.Add(RowWidget);
	}
}

UTableWidget::UTableWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<URowWidget> WBP_Row(
		TEXT("/Game/UI/AppWidgets/TaskManager/WBP_RowWidget")
	);

	checkf(WBP_Row.Succeeded(), TEXT("Failed to find WBP_RowWidget at /Game/UI/AppWidgets/TaskManager/WBP_RowWidget"));
	if (WBP_Row.Succeeded())
		RowWidgetClass = WBP_Row.Class;
}

void UTableWidget::NativeConstruct()
{
	Super::NativeConstruct();


	TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager)
	TimeManager->OnTimeChanged.AddDynamic(this, &UTableWidget::OnTimeChanged);

	TaskManager = GetGameInstance()->GetSubsystem<UTaskManager>();
	check(TaskManager)
	
	UQASubsystem* QA = GetGameInstance()->GetSubsystem<UQASubsystem>();
	check(QA);
	QA->OnSubmitTaskForTesting.AddDynamic(this, &UTableWidget::UpdateTable);
	
	UpdateTable();
}

void UTableWidget::NativeDestruct()
{
	if (TimeManager)
		TimeManager->OnTimeChanged.RemoveDynamic(this, &UTableWidget::OnTimeChanged);
	
	for (URowWidget* RowWidget : RowWidgets)
	{
		if (RowWidget)
			RowWidget->RemoveFromParent();
	}
	RowWidgets.Empty();
	
	Super::NativeDestruct();
}

void UTableWidget::OnTimeChanged()
{
	UpdateTable();
}

FString UTableWidget::BuildEstimatedHoursString(UTask* Task) const
{
	if (!Task)
		return TEXT("");

	TArray<FString> Parts;

	// Основная оценка
	Parts.Add(FString::Printf(TEXT("%d"), Task->GetEstimatedHours()));

	// Дополнительные часы
	const int32 Additional = Task->GetMaxAdditionalHours();
	if (Additional > 0)
	{
		Parts.Add(FString::Printf(TEXT("%d"), Additional));
	}

	// Stuck-часы
	const int32 Stuck = Task->GetMaxDeveloperStuckHours();
	if (Stuck > 0)
	{
		Parts.Add(FString::Printf(TEXT("%d"), Stuck));
	}

	// Пример: "10 + 5 + 3 h"
	FString Result = FString::Join(Parts, TEXT(" + "));
	Result += TEXT(" ч");

	return Result;
}
