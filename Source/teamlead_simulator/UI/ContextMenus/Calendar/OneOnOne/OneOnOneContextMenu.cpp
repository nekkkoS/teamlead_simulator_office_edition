// Fill out your copyright notice in the Description page of Project Settings.


#include "OneOnOneContextMenu.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/EventManagerSubSystem/EventManagerSubsystem.h"
#include "teamlead_simulator/Core/Teammate/Teammate.h"
#include "teamlead_simulator/Core/TeammateManager/TeammateManager.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/ActionFinishedWidget/ActionFinishedWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

UOneOnOneContextMenu::UOneOnOneContextMenu(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UActionFinishedWidget> WBP_ActionFinished(
		TEXT("/Game/UI/WBP_ActionFinished")
	);
	if (WBP_ActionFinished.Succeeded())
		ActionFinishedWidgetClass = WBP_ActionFinished.Class;
	check(ActionFinishedWidgetClass)
}

void UOneOnOneContextMenu::NativeConstruct()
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
	ConnectToMeetingBtn->OnClicked.AddDynamic(this, &UOneOnOneContextMenu::ConnectToMeetingBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UOneOnOneContextMenu::HandleBackgroundBtnClickedFromHUD);
}

void UOneOnOneContextMenu::NativeDestruct()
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
	ConnectToMeetingBtn->OnClicked.RemoveDynamic(this, &UOneOnOneContextMenu::ConnectToMeetingBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.RemoveDynamic(this, &UOneOnOneContextMenu::HandleBackgroundBtnClickedFromHUD);
	
	Super::NativeDestruct();
}

void UOneOnOneContextMenu::ConnectToMeetingBtnClicked()
{
	if (UEventManagerSubsystem* EventManager = GetGameInstance()->GetSubsystem<UEventManagerSubsystem>())
		EventManager->SetTrueAttendOneOnOne();

	if (auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>())
		TimeManager->AdvanceTime(1);

	ShowActionFinishedWidget();
	RemoveFromParent();
}

void UOneOnOneContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}

void UOneOnOneContextMenu::ShowActionFinishedWidget() const
{
	UActionFinishedWidget* ActionFinishedWgt = CreateWidget<UActionFinishedWidget>(
		GetWorld(), ActionFinishedWidgetClass);
	if (!ActionFinishedWgt)
	{
		UE_LOG(LogTemp, Error, TEXT("ActionFinishedWgt was not create"));
		return;
	}

	auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	auto* TeammateManager = GetGameInstance()->GetSubsystem<UTeammateManager>();

	if (!TimeManager || !TeammateManager)
		return;

	UTeammate* Teammate = nullptr;
	const EGameDayOfWeek DayOfWeek = TimeManager->GetCurrentDayOfWeek();
	if (DayOfWeek == EGameDayOfWeek::Monday)
		Teammate = TeammateManager->TeammatesArray[0];
	else if (DayOfWeek == EGameDayOfWeek::Wednesday)
		Teammate = TeammateManager->TeammatesArray[1];
	else if (DayOfWeek == EGameDayOfWeek::Friday)
		Teammate = TeammateManager->TeammatesArray[2];

	TArray<FText> ActionFinishedTexts = {
		FText::FromString(TEXT("Созвон с {Name} прошёл продуктивно: 10 минут говорили о работе, 20 — о том, почему дедлайны всегда внезапны. [+Положение в компании]")),
		FText::FromString(TEXT("Созвон с {Name} напоминал сеанс терапии, только без дивана и за счёт компании. [+Положение в компании]")),
		FText::FromString(TEXT("Вы обсудили с {Name} всё: работу, дедлайны и почему в календаре снова нет свободных слотов. [+Положение в компании]")),
		FText::FromString(TEXT("Созвон с {Name} прошёл успешно — никто не плакал и это уже победа. [+Положение в компании]")),
		FText::FromString(TEXT("Разговор с {Name} был долгим, но полезным. По крайней мере, для психического здоровья команды. [+Положение в компании]")),
		FText::FromString(TEXT("Созвон с {Name} закончился планом действий и лёгким чувством тимлидской ответственности. [+Положение в компании]")),
		FText::FromString(TEXT("После созвона с {Name} стало ясно: работы меньше не стало, но стало спокойнее. [+Положение в компании]")),
		FText::FromString(TEXT("Созвон с {Name} напоминал мини-экзамен: вопросы, ответы и немного паники, но всё под контролем. [+Положение в компании]")),
		FText::FromString(TEXT("Вы обсудили с {Name} задачи, дедлайны и почему мир устроен так, что всегда есть что доделывать. [+Положение в компании]")),
		FText::FromString(TEXT("Разговор с {Name} прошёл без криков, что уже почти магия для тимлида. [+Положение в компании]")),
		FText::FromString(TEXT("Созвон с {Name} был живым, смешным и слегка нервным — идеальная доза корпоративного реализма. [+Положение в компании]"))
	};

	const int32 RandomIndex = FMath::RandRange(0, ActionFinishedTexts.Num() - 1);

	const FText TeammateName = FText::FromString(Teammate->GetTeammateNameInTvoritPadezh());
	FFormatNamedArguments Args;
	Args.Add(TEXT("Name"), TeammateName);
	const FText ResultText = FText::Format(ActionFinishedTexts[RandomIndex], Args);
	
	ActionFinishedWgt->SetActionFinishedText(ResultText);
	ActionFinishedWgt->SetOuterBorderColorGreen();
	ActionFinishedWgt->AddToViewport();
}
