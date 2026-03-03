// Fill out your copyright notice in the Description page of Project Settings.


#include "MainPartOfTheTaskIsReadyWidget.h"

#include "Components/Button.h"
#include "Components/SizeBox.h"
#include "Components/VerticalBox.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/ActionFinishedWidget/ActionFinishedWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

UMainPartOfTheTaskIsReadyWidget::UMainPartOfTheTaskIsReadyWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UActionFinishedWidget> WBP_ActionFinished(
		TEXT("/Game/UI/WBP_ActionFinished")
	);
	if (WBP_ActionFinished.Succeeded())
		ActionFinishedWidgetClass = WBP_ActionFinished.Class;
	check(ActionFinishedWidgetClass)
}

void UMainPartOfTheTaskIsReadyWidget::NativeConstruct()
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

	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UMainPartOfTheTaskIsReadyWidget::HandleBackgroundBtnClickedFromHUD);
	SendToQABtn->OnClicked.AddDynamic(this, &UMainPartOfTheTaskIsReadyWidget::SendToQABtnClicked);
	WriteTestsBtn->OnClicked.AddDynamic(this, &UMainPartOfTheTaskIsReadyWidget::WriteTestsBtnClicked);
	WriteQAInstructionsBtn->OnClicked.AddDynamic(this, &UMainPartOfTheTaskIsReadyWidget::WriteQAInstructionsBtnClicked);
	ThinkAgainBtn->OnClicked.AddDynamic(this, &UMainPartOfTheTaskIsReadyWidget::ThinkAgainBtnClicked);

	UTeamLeadSubsystem* TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>();
	check(TeamLead)

	if (TeamLead->GetCurrentTask()->GetIsTestsWritten())
		BtnsVerticalBox->RemoveChild(WriteTestsSizeBox);

	if (TeamLead->GetCurrentTask()->GetIsQAInstructionsWritten())
		BtnsVerticalBox->RemoveChild(WriteQAInstructionsSizeBox);
}

void UMainPartOfTheTaskIsReadyWidget::NativeDestruct()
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

	HUDWidget->OnBackgroundBtnClicked.RemoveDynamic(this, &UMainPartOfTheTaskIsReadyWidget::HandleBackgroundBtnClickedFromHUD);
	SendToQABtn->OnClicked.RemoveDynamic(this, &UMainPartOfTheTaskIsReadyWidget::SendToQABtnClicked);
	WriteTestsBtn->OnClicked.RemoveDynamic(this, &UMainPartOfTheTaskIsReadyWidget::WriteTestsBtnClicked);
	WriteQAInstructionsBtn->OnClicked.RemoveDynamic(this, &UMainPartOfTheTaskIsReadyWidget::WriteQAInstructionsBtnClicked);
	ThinkAgainBtn->OnClicked.RemoveDynamic(this, &UMainPartOfTheTaskIsReadyWidget::ThinkAgainBtnClicked);
	
	Super::NativeDestruct();
}

void UMainPartOfTheTaskIsReadyWidget::SendToQABtnClicked()
{
	if (UTeamLeadSubsystem* TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>())
		TeamLead->SendToQACurrentTask();

	ShowActionFinishedWidgetSendToQA();
	RemoveFromParent();
}

void UMainPartOfTheTaskIsReadyWidget::WriteTestsBtnClicked()
{
	if (UTeamLeadSubsystem* TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>())
		TeamLead->WriteTests();

	auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	if (!TimeManager)
		return;
	TimeManager->AdvanceTime(1);

	ShowActionFinishedWidgetWriteTests();
	RemoveFromParent();
}

void UMainPartOfTheTaskIsReadyWidget::WriteQAInstructionsBtnClicked()
{
	if (UTeamLeadSubsystem* TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>())
		TeamLead->WriteQAInstructions();

	auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	if (!TimeManager)
		return;
	TimeManager->AdvanceTime(1);

	ShowActionFinishedWidgetWriteQAInstructions();
	RemoveFromParent();
}

void UMainPartOfTheTaskIsReadyWidget::ThinkAgainBtnClicked()
{
	BlurOffAndRemoveWidget();
}

void UMainPartOfTheTaskIsReadyWidget::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}

void UMainPartOfTheTaskIsReadyWidget::BlurOffAndRemoveWidget()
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

void UMainPartOfTheTaskIsReadyWidget::ShowActionFinishedWidgetSendToQA() const
{
	UActionFinishedWidget* ActionFinishedWgt = CreateWidget<UActionFinishedWidget>(
		GetWorld(), ActionFinishedWidgetClass);
	if (!ActionFinishedWgt)
	{
		UE_LOG(LogTemp, Error, TEXT("ActionFinishedWgt was not create"));
		return;
	}

	TArray<FText> ActionFinishedTexts = {
		FText::FromString(TEXT("С чувством выполненного долга, вы передали задачу тестировщикам."))
	};

	const int32 RandomIndex = FMath::RandRange(0, ActionFinishedTexts.Num() - 1);
	const FText ResultText = ActionFinishedTexts[RandomIndex];

	ActionFinishedWgt->SetActionFinishedText(ResultText);
	ActionFinishedWgt->SetOuterBorderColorGreen();
	ActionFinishedWgt->AddToViewport();
}

void UMainPartOfTheTaskIsReadyWidget::ShowActionFinishedWidgetWriteTests() const
{
	UActionFinishedWidget* ActionFinishedWgt = CreateWidget<UActionFinishedWidget>(
		GetWorld(), ActionFinishedWidgetClass);
	if (!ActionFinishedWgt)
	{
		UE_LOG(LogTemp, Error, TEXT("ActionFinishedWgt was not create"));
		return;
	}

	TArray<FText> ActionFinishedTexts = {
		FText::FromString(TEXT("Поймав по пути пару багов, вы покрыли большую часть кода тестами. На душе стало чуть-чуть спокойнее."))
	};

	const int32 RandomIndex = FMath::RandRange(0, ActionFinishedTexts.Num() - 1);
	const FText ResultText = ActionFinishedTexts[RandomIndex];

	ActionFinishedWgt->SetActionFinishedText(ResultText);
	ActionFinishedWgt->SetOuterBorderColorGreen();
	ActionFinishedWgt->AddToViewport();
}

void UMainPartOfTheTaskIsReadyWidget::ShowActionFinishedWidgetWriteQAInstructions() const
{
	UActionFinishedWidget* ActionFinishedWgt = CreateWidget<UActionFinishedWidget>(
		GetWorld(), ActionFinishedWidgetClass);
	if (!ActionFinishedWgt)
	{
		UE_LOG(LogTemp, Error, TEXT("ActionFinishedWgt was not create"));
		return;
	}

	TArray<FText> ActionFinishedTexts = {
		FText::FromString(TEXT("Попытавшись успокоить совесть, вы подробно описали изменения сделанные в задаче и моменты, которые нужно тщательно протестировать. Это точно должно упростить и ускорить процесс QA."))
	};

	const int32 RandomIndex = FMath::RandRange(0, ActionFinishedTexts.Num() - 1);
	const FText ResultText = ActionFinishedTexts[RandomIndex];

	ActionFinishedWgt->SetActionFinishedText(ResultText);
	ActionFinishedWgt->SetOuterBorderColorGreen();
	ActionFinishedWgt->AddToViewport();
}
