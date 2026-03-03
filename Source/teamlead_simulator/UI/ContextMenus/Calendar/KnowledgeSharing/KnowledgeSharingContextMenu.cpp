// Fill out your copyright notice in the Description page of Project Settings.


#include "KnowledgeSharingContextMenu.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/ActionFinishedWidget/ActionFinishedWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

UKnowledgeSharingContextMenu::UKnowledgeSharingContextMenu(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UActionFinishedWidget> WBP_ActionFinished(
		TEXT("/Game/UI/WBP_ActionFinished")
	);
	if (WBP_ActionFinished.Succeeded())
		ActionFinishedWidgetClass = WBP_ActionFinished.Class;
	check(ActionFinishedWidgetClass)
}

void UKnowledgeSharingContextMenu::NativeConstruct()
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
	ConnectToKnowledgeSharingBtn->OnClicked.AddDynamic(this, &UKnowledgeSharingContextMenu::ConnectToKnowledgeSharingBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UKnowledgeSharingContextMenu::HandleBackgroundBtnClickedFromHUD);
}

void UKnowledgeSharingContextMenu::NativeDestruct()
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
	ConnectToKnowledgeSharingBtn->OnClicked.RemoveDynamic(this, &UKnowledgeSharingContextMenu::ConnectToKnowledgeSharingBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.RemoveDynamic(this, &UKnowledgeSharingContextMenu::HandleBackgroundBtnClickedFromHUD);
	
	Super::NativeDestruct();
}

void UKnowledgeSharingContextMenu::ConnectToKnowledgeSharingBtnClicked()
{
	if (auto* TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>())
		TeamLead->ModifyProductivity(20);
	
	if (auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>())
		TimeManager->AdvanceTime(1);

	ShowActionFinishedWidget();
	RemoveFromParent();
}

void UKnowledgeSharingContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}

void UKnowledgeSharingContextMenu::ShowActionFinishedWidget() const
{
	UActionFinishedWidget* ActionFinishedWgt = CreateWidget<UActionFinishedWidget>(
		GetWorld(), ActionFinishedWidgetClass);
	if (!ActionFinishedWgt)
	{
		UE_LOG(LogTemp, Error, TEXT("ActionFinishedWgt was not create"));
		return;
	}

	TArray<FText> ActionFinishedTexts = {
		FText::FromString(TEXT("Обучение закончилось, а вы всё ещё задаётесь вопросом: 'А кто вообще проверяет, что мы усвоили?' [+Продуктивность]")),
		FText::FromString(TEXT("Сегодняшнее обучение напоминало квест: много заданий, немного практики и шанс прокачать навыки. [+Продуктивность]")),
		FText::FromString(TEXT("Сегодняшний тренинг научил вас главному: иногда полезно притворяться, что понимаешь смысл слайдов. [+Продуктивность]")),
		FText::FromString(TEXT("Вы слушали, делали заметки и мысленно планировали, как сделать вид, что внедряете новые методики. [+Продуктивность]")),
		FText::FromString(TEXT("Сегодняшнее обучение доказало, что умение кивать — это ключевой навык любого офиса. [+Продуктивность]")),
		FText::FromString(TEXT("Обучение прошло, вы сделали вид, что записываете заметки, хотя тайком планировали отпуск. [+Продуктивность]")),
		FText::FromString(TEXT("Сегодняшняя лекция напоминала сериал: чуть пропустил и уже ничего не понимаешь. [+Продуктивность]")),
		FText::FromString(TEXT("Тренинг напоминал RPG: много заданий, неожиданные баги и немного фана. [+Продуктивность]"))
	};

	const int32 RandomIndex = FMath::RandRange(0, ActionFinishedTexts.Num() - 1);
	const FText ResultText = ActionFinishedTexts[RandomIndex];

	ActionFinishedWgt->SetActionFinishedText(ResultText);
	ActionFinishedWgt->SetOuterBorderColorGreen();
	ActionFinishedWgt->AddToViewport();
}
