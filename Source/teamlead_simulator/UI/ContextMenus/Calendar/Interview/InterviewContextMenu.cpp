// Fill out your copyright notice in the Description page of Project Settings.


#include "InterviewContextMenu.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/EventManagerSubSystem/EventManagerSubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/ActionFinishedWidget/ActionFinishedWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

UInterviewContextMenu::UInterviewContextMenu(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UActionFinishedWidget> WBP_ActionFinished(
		TEXT("/Game/UI/WBP_ActionFinished")
	);
	if (WBP_ActionFinished.Succeeded())
		ActionFinishedWidgetClass = WBP_ActionFinished.Class;
	check(ActionFinishedWidgetClass)
}

void UInterviewContextMenu::NativeConstruct()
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
	ConnectToInterviewBtn->OnClicked.AddDynamic(this, &UInterviewContextMenu::ConnectToInterviewBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UInterviewContextMenu::HandleBackgroundBtnClickedFromHUD);
}

void UInterviewContextMenu::NativeDestruct()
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
	ConnectToInterviewBtn->OnClicked.RemoveDynamic(this, &UInterviewContextMenu::ConnectToInterviewBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.RemoveDynamic(this, &UInterviewContextMenu::HandleBackgroundBtnClickedFromHUD);
	
	Super::NativeDestruct();
}

void UInterviewContextMenu::ConnectToInterviewBtnClicked()
{
	if (UEventManagerSubsystem* EventManager = GetGameInstance()->GetSubsystem<UEventManagerSubsystem>())
		EventManager->SetTrueAttendInterview();

	if (auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>())
		TimeManager->AdvanceTime(2);
	
	ShowActionFinishedWidget();
	RemoveFromParent();
}

void UInterviewContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}

void UInterviewContextMenu::ShowActionFinishedWidget() const
{
	UActionFinishedWidget* ActionFinishedWgt = CreateWidget<UActionFinishedWidget>(
		GetWorld(), ActionFinishedWidgetClass);
	if (!ActionFinishedWgt)
	{
		UE_LOG(LogTemp, Error, TEXT("ActionFinishedWgt was not create"));
		return;
	}

	TArray<FText> ActionFinishedTexts = {
		FText::FromString(TEXT("Собеседование прошло успешно — удалось оценить навыки и мотивацию кандидата. [+Положение в компании]")),
		FText::FromString(TEXT("Вы внимательно слушали ответы кандидата и сделали заметки для объективной оценки. [+Положение в компании]")),
		FText::FromString(TEXT("Сегодняшний кандидат был слишком скромным в рассказе о своём опыте, не хватало конкретики. [+Положение в компании]")),
		FText::FromString(TEXT("Интервью закончилось, и впечатление осталось смешанное: есть потенциал, но ещё многому нужно учиться. [+Положение в компании]")),
		FText::FromString(TEXT("Интервью прошло спокойно, хотя кандидат иногда говорил слишком обобщённо. [+Положение в компании]")),
		FText::FromString(TEXT("Интервью прошло с трудом: кандидат иногда путался в ответах. [+Положение в компании]"))
	};

	const int32 RandomIndex = FMath::RandRange(0, ActionFinishedTexts.Num() - 1);
	const FText ResultText = ActionFinishedTexts[RandomIndex];

	ActionFinishedWgt->SetActionFinishedText(ResultText);
	ActionFinishedWgt->SetOuterBorderColorGreen();
	ActionFinishedWgt->AddToViewport();
}
