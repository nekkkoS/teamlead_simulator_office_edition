// Fill out your copyright notice in the Description page of Project Settings.


#include "LunchContextMenu.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/ActionFinishedWidget/ActionFinishedWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

ULunchContextMenu::ULunchContextMenu(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UActionFinishedWidget> WBP_LunchFinished(
		TEXT("/Game/UI/WBP_ActionFinished")
	);
	if (WBP_LunchFinished.Succeeded())
		ActionFinishedWidgetClass = WBP_LunchFinished.Class;
	check(ActionFinishedWidgetClass)
}

void ULunchContextMenu::NativeConstruct()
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
	HaveLunchBtn->OnClicked.AddDynamic(this, &ULunchContextMenu::HaveLunchBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &ULunchContextMenu::HandleBackgroundBtnClickedFromHUD);
}

void ULunchContextMenu::NativeDestruct()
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
	HaveLunchBtn->OnClicked.RemoveDynamic(this, &ULunchContextMenu::HaveLunchBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.RemoveDynamic(this, &ULunchContextMenu::HandleBackgroundBtnClickedFromHUD);
	
	Super::NativeDestruct();
}

void ULunchContextMenu::HaveLunchBtnClicked()
{
	if (auto* TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>())
		TeamLead->ModifyHealth(20);

	if (auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>())
		TimeManager->AdvanceTime(1);

	ShowActionFinishedWidget();
	RemoveFromParent();
}

void ULunchContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}

void ULunchContextMenu::ShowActionFinishedWidget() const
{
	UActionFinishedWidget* ActionFinishedWgt = CreateWidget<UActionFinishedWidget>(
		GetWorld(), ActionFinishedWidgetClass);
	if (!ActionFinishedWgt)
	{
		UE_LOG(LogTemp, Error, TEXT("ActionFinishedWgt was not create"));
		return;
	}

	TArray<FText> ActionFinishedTexts = {
		FText::FromString(TEXT("Вы вспомнили, что забота о себе — тоже часть работы. [+Физ. здоровье]")),
		FText::FromString(TEXT("Обед помог немного выдохнуть и собраться с мыслями. [+Физ. здоровье]")),
		FText::FromString(TEXT("Вы позволили себе паузу и это пошло на пользу. [+Физ. здоровье]")),
		FText::FromString(TEXT("Иногда тарелка еды решает больше, чем митинг. [+Физ. здоровье]")),
		FText::FromString(TEXT("Небольшой перерыв восстановил ваши силы. [+Физ. здоровье]")),
		FText::FromString(TEXT("Обед был настолько хорош, что вы почти забыли о дедлайнах. [+Физ. здоровье]")),
		FText::FromString(TEXT("Вы поели и временно перестали быть злым тимлидом. [+Физ. здоровье]")),
		FText::FromString(TEXT("Калории загружены успешно. [+Физ. здоровье]")),
		FText::FromString(TEXT("Вы съели всё до последней крошки и остались довольны. [+Физ. здоровье]")),
		FText::FromString(TEXT("Не ресторан, но очень даже неплохо. [+Физ. здоровье]")),
		FText::FromString(TEXT("Вы наконец-то нашли время нормально поесть. [+Физ. здоровье]")),
		FText::FromString(TEXT("Вы поели и немного восстановили силы. [+Физ. здоровье]")),
		FText::FromString(TEXT("Обед прошёл без сюрпризов, но вы явно почувствовали себя лучше. [+Физ. здоровье]"))
	};

	const int32 RandomIndex = FMath::RandRange(0, ActionFinishedTexts.Num() - 1);
	const FText ResultText = ActionFinishedTexts[RandomIndex];

	ActionFinishedWgt->SetActionFinishedText(ResultText);
	ActionFinishedWgt->SetOuterBorderColorGreen();
	ActionFinishedWgt->AddToViewport();
}
