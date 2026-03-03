// Fill out your copyright notice in the Description page of Project Settings.


#include "DaylykTaskRowWidget.h"

#include "Components/TextBlock.h"
#include "teamlead_simulator/Core/Task/Task.h"

void UDaylykTaskRowWidget::SetTaskNameText(const UTask* Task) const
{
	check(TaskNameText)
	check(Task)

	TArray<FString> SkillNames;

	for (EProgrammerSkillName Skill : Task->RequiredSkills)
	{
		// Получаем DisplayName из enum
		const UEnum* EnumPtr = StaticEnum<EProgrammerSkillName>();
		if (EnumPtr)
		{
			FText SkillText = EnumPtr->GetDisplayNameTextByValue(static_cast<int64>(Skill));
			SkillNames.Add(SkillText.ToString());
		}
	}

	const FString SkillsString = FString::Join(SkillNames, TEXT(", "));

	// Формируем итоговую строку
	const FString FinalText = FString::Printf(
TEXT("Предложить взять [%s] %s"), *SkillsString, *Task->GetTaskName()
	);

	TaskNameText->SetText(FText::FromString(FinalText));
}
