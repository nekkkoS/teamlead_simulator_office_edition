// Fill out your copyright notice in the Description page of Project Settings.


#include "TeamLeadSyncContextMenu.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/EventManagerSubSystem/EventManagerSubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/ActionFinishedWidget/ActionFinishedWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

UTeamLeadSyncContextMenu::UTeamLeadSyncContextMenu(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UActionFinishedWidget> WBP_ActionFinished(
		TEXT("/Game/UI/WBP_ActionFinished")
	);
	if (WBP_ActionFinished.Succeeded())
		ActionFinishedWidgetClass = WBP_ActionFinished.Class;
	check(ActionFinishedWidgetClass)
}

void UTeamLeadSyncContextMenu::NativeConstruct()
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
	ConnectToTeamLeadSyncBtn->OnClicked.AddDynamic(this, &UTeamLeadSyncContextMenu::ConnectToTeamLeadSyncBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UTeamLeadSyncContextMenu::HandleBackgroundBtnClickedFromHUD);
}

void UTeamLeadSyncContextMenu::NativeDestruct()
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
	ConnectToTeamLeadSyncBtn->OnClicked.RemoveDynamic(this, &UTeamLeadSyncContextMenu::ConnectToTeamLeadSyncBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.RemoveDynamic(this, &UTeamLeadSyncContextMenu::HandleBackgroundBtnClickedFromHUD);
	
	Super::NativeDestruct();
}

void UTeamLeadSyncContextMenu::ConnectToTeamLeadSyncBtnClicked()
{
	if (UEventManagerSubsystem* EventManager = GetGameInstance()->GetSubsystem<UEventManagerSubsystem>())
		EventManager->SetTrueAttendTeamLeadSync();

	if (auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>())
		TimeManager->AdvanceTime(1);
	
	ShowActionFinishedWidget();
	RemoveFromParent();
}

void UTeamLeadSyncContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}

void UTeamLeadSyncContextMenu::ShowActionFinishedWidget()
{
	UActionFinishedWidget* ActionFinishedWgt = CreateWidget<UActionFinishedWidget>(
		GetWorld(), ActionFinishedWidgetClass);
	if (!ActionFinishedWgt)
	{
		UE_LOG(LogTemp, Error, TEXT("ActionFinishedWgt was not create"));
		return;
	}

	TArray<FText> ActionFinishedTexts = {
		FText::FromString(TEXT("На сегодняшнем синке обсуждали всё и ничего одновременно. [+Положение в компании]")),
		FText::FromString(TEXT("Созвон с тимлидами: слов больше, чем действий, и это абсолютно нормально. [+Положение в компании]")),
		FText::FromString(TEXT("Сегодня никто не забыл микрофон — прогресс! [+Положение в компании]")),
		FText::FromString(TEXT("Синк прошёл, а кофе закончился раньше, чем можно было обсудить задачи. [+Положение в компании]")),
		FText::FromString(TEXT("На созвоне обсуждали планы, дедлайны и чувство выгорания — полный комплект. [+Положение в компании]")),
		FText::FromString(TEXT("Созвон показал, что выживут только те, кто умеет кивать и пить кофе одновременно. [+Положение в компании]")),
		FText::FromString(TEXT("Синк закончился, и вы сделали глубокий вдох, думая: 'Да, я тимлид. Надо ещё кофе'. [+Положение в компании]")),
		FText::FromString(TEXT("Созвон оказался мини-боссом по терпению: диалогов много, решений почти нет. [+Положение в компании]")),
		FText::FromString(TEXT("Обсуждали новый билд и поняли, что багов стало так много, что они уже часть архитектуры. [+Положение в компании]")),
		FText::FromString(TEXT("Обсудили баги и поняли, что пользователи найдут абсолютно всё, что мы забыли протестировать. [+Положение в компании]")),
		FText::FromString(TEXT("Обсудили спринт, новый билд и поняли, что баги — это часть корпоративной экосистемы. [+Положение в компании]")),
		FText::FromString(TEXT("Обсудили фичи и баги, и поняли, что планировать что-то всерьёз — это просто иллюзия. [+Положение в компании]")),
	};

	const int32 RandomIndex = FMath::RandRange(0, ActionFinishedTexts.Num() - 1);
	const FText ResultText = ActionFinishedTexts[RandomIndex];

	ActionFinishedWgt->SetActionFinishedText(ResultText);
	ActionFinishedWgt->SetOuterBorderColorGreen();
	ActionFinishedWgt->AddToViewport();
}
