// Fill out your copyright notice in the Description page of Project Settings.


#include "WorkOnCurrentTaskWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/ActionFinishedWidget/ActionFinishedWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

UWorkOnCurrentTaskWidget::UWorkOnCurrentTaskWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UActionFinishedWidget> WBP_ActionFinished(
		TEXT("/Game/UI/WBP_ActionFinished")
	);
	if (WBP_ActionFinished.Succeeded())
		ActionFinishedWidgetClass = WBP_ActionFinished.Class;
	check(ActionFinishedWidgetClass)
}

void UWorkOnCurrentTaskWidget::NativeConstruct()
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

	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UWorkOnCurrentTaskWidget::HandleBackgroundBtnClickedFromHUD);
	WorkOnCurrentTaskBtn->OnClicked.AddDynamic(this, &UWorkOnCurrentTaskWidget::WorkOnCurrentTaskBtnClicked);
	ThinkAgainBtn->OnClicked.AddDynamic(this, &UWorkOnCurrentTaskWidget::ThinkAgainBtnClicked);

	UTeamLeadSubsystem* TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>();
	if (!TeamLead)
		return;

	const UTask* CurrentTeamLeadTask = TeamLead->GetCurrentTask();
	if (!CurrentTeamLeadTask)
		return;

	if (CurrentTeamLeadTask->GetTimeSpentHours() == 0)
		MainText->SetText(FText::FromString(TEXT("В этой задаче совсем ничего не сделано время поработать?")));
	else
		MainText->SetText(FText::FromString(TEXT("В текущей задаче ещё есть над чем работать")));
}

void UWorkOnCurrentTaskWidget::NativeDestruct()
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

	HUDWidget->OnBackgroundBtnClicked.RemoveDynamic(this, &UWorkOnCurrentTaskWidget::HandleBackgroundBtnClickedFromHUD);
	WorkOnCurrentTaskBtn->OnClicked.RemoveDynamic(this, &UWorkOnCurrentTaskWidget::WorkOnCurrentTaskBtnClicked);
	ThinkAgainBtn->OnClicked.RemoveDynamic(this, &UWorkOnCurrentTaskWidget::ThinkAgainBtnClicked);
	Super::NativeDestruct();
}

void UWorkOnCurrentTaskWidget::WorkOnCurrentTaskBtnClicked()
{
	UTeamLeadSubsystem* TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>();
	if (!TeamLead)
		return;
	TeamLead->WorkOnTask();

	if (auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>())
		TimeManager->AdvanceTime(1);
	
	BlurOffAndRemoveWidget();
}

void UWorkOnCurrentTaskWidget::ThinkAgainBtnClicked()
{
	BlurOffAndRemoveWidget();
}

void UWorkOnCurrentTaskWidget::BlurOffAndRemoveWidget()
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
	HUDWidget->BlurOff();
	RemoveFromParent();
}

void UWorkOnCurrentTaskWidget::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}

void UWorkOnCurrentTaskWidget::ShowActionFinishedWidget() const
{
	UActionFinishedWidget* ActionFinishedWgt = CreateWidget<UActionFinishedWidget>(
		GetWorld(), ActionFinishedWidgetClass);
	if (!ActionFinishedWgt)
	{
		UE_LOG(LogTemp, Error, TEXT("ActionFinishedWgt was not create"));
		return;
	}

	TArray<FText> ActionFinishedTexts = {
		FText::FromString(TEXT("Хрустнув пальцами, вы приступили к работе. Спустя час непрерывного стука по клавиатуре вы наконец дошли до состояния, когда можно сделать коммит.")),
		/*FText::FromString(TEXT("Час борьбы с задачей и странными зависимостями прошёл, коммит готов.")),
		FText::FromString(TEXT("Погрузившись в код, вы неожиданно обнаружили пару сюрпризов… и исправили их.")),
		FText::FromString(TEXT("Вы написали несколько функций, протестировали их на глаз, и кажется, всё работает...")),
		FText::FromString(TEXT("Погружение в задачу полностью захватило вас, но прогресс виден, и коммит готов.")),
		FText::FromString(TEXT("Кажется, вы почти достигли мастерства: код работает, хотя вы до сих пор не понимаете, как.")),
		FText::FromString(TEXT("Спустя пару кофе и пару перерывов, вы наконец дописали нужный кусок кода.")),
		FText::FromString(TEXT("Вы сосредоточились, экран засветился от количества открытых вкладок, но задача постепенно приближается к завершению.")),
		FText::FromString(TEXT("Вы открыли IDE, сделали глубокий вдох и начали писать код. Спустя час коммит готов.")),
		FText::FromString(TEXT("Клавиши стучали, окна IDE летали, но вы всё-таки довели задачу до коммита."))*/
	};

	const int32 RandomIndex = FMath::RandRange(0, ActionFinishedTexts.Num() - 1);
	const FText ResultText = ActionFinishedTexts[RandomIndex];

	ActionFinishedWgt->SetActionFinishedText(ResultText);
	ActionFinishedWgt->AddToViewport();
}
