// Fill out your copyright notice in the Description page of Project Settings.


#include "CodeEditorWidget.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/AppWidgets/CodeEditor/MainPartOfTheTaskIsReadyWidget/MainPartOfTheTaskIsReadyWidget.h"
#include "teamlead_simulator/UI/AppWidgets/CodeEditor/OpenTaskManagerForNextTaskWidget/OpenTaskManagerForNextTaskWidget.h"
#include "teamlead_simulator/UI/AppWidgets/CodeEditor/WorkOnCurrentTaskWidget/WorkOnCurrentTaskWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

UCodeEditorWidget::UCodeEditorWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UWorkOnCurrentTaskWidget> WBP_WorkOnCurrentTask(
		TEXT("/Game/UI/AppWidgets/CodeEditor/WBP_WorkOnCurrentTask")
	);
	if (WBP_WorkOnCurrentTask.Succeeded())
		WorkOnCurrentTaskWidgetClass = WBP_WorkOnCurrentTask.Class;
	
	static ConstructorHelpers::FClassFinder<UOpenTaskManagerForNextTaskWidget> WBP_OpenTaskManagerForNextTask(
		TEXT("/Game/UI/AppWidgets/CodeEditor/WBP_OpenTaskManagerForNextTask")
	);
	if (WBP_OpenTaskManagerForNextTask.Succeeded())
		OpenTaskManagerForNextTaskWidgetClass = WBP_OpenTaskManagerForNextTask.Class;

	static ConstructorHelpers::FClassFinder<UMainPartOfTheTaskIsReadyWidget> WBP_MainPartOfTheTaskIsReady(
		TEXT("/Game/UI/AppWidgets/CodeEditor/WBP_MainPartOfTheTaskIsReady")
	);
	if (WBP_MainPartOfTheTaskIsReady.Succeeded())
		MainPartOfTheTaskIsReadyWidgetClass = WBP_MainPartOfTheTaskIsReady.Class;
}

void UCodeEditorWidget::NativeConstruct()
{
	Super::NativeConstruct();
	WorkBtn->OnClicked.AddDynamic(this, &UCodeEditorWidget::WorkButtonClicked);
	UTimeManager* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager);
	TimeManager->OnTimeChanged.AddDynamic(this, &UCodeEditorWidget::OnTimeChanged);
}

void UCodeEditorWidget::NativeDestruct()
{
	UTimeManager* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager);
	TimeManager->OnTimeChanged.RemoveDynamic(this, &UCodeEditorWidget::OnTimeChanged);
	WorkBtn->OnClicked.RemoveDynamic(this, &UCodeEditorWidget::WorkButtonClicked);
	Super::NativeDestruct();
}

void UCodeEditorWidget::WorkButtonClicked()
{
	UTeamLeadSubsystem* TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>();
	if (!TeamLead)
		return;

	if (TeamLead->IsAvailable())
		ShowOpenTaskManagerForNextTaskWidget();
	else
	{
		if (TeamLead->GetCurrentTask()->GetRemainingHours() == 0)
		{
			ShowMainPartOfTheTaskIsReadyWidget();
		}
		else
		{
			ShowWorkOnCurrentTaskWidget();
		}
	}

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;
	HUDWidget->BlurOn();
}

void UCodeEditorWidget::ShowWorkOnCurrentTaskWidget() const
{
	if (!WorkOnCurrentTaskWidgetClass)
	{
		UE_LOG(LogTemp, Error, TEXT("WorkOnCurrentTaskWidgetClass is not set"));
		return;
	}

	UWorkOnCurrentTaskWidget* WorkOnCurrentTaskWidget = CreateWidget<UWorkOnCurrentTaskWidget>(
		GetWorld(), WorkOnCurrentTaskWidgetClass
		);
	
	if (!WorkOnCurrentTaskWidget)
	{
		UE_LOG(LogTemp, Error, TEXT("WorkOnCurrentTaskWidget was not create"));
		return;
	}
	WorkOnCurrentTaskWidget->AddToViewport();
}

void UCodeEditorWidget::ShowOpenTaskManagerForNextTaskWidget() const
{
	if (!OpenTaskManagerForNextTaskWidgetClass)
	{
		UE_LOG(LogTemp, Error, TEXT("OpenTaskManagerForNextTaskWidgetClass is not set"));
		return;
	}

	UOpenTaskManagerForNextTaskWidget* OpenTaskManagerForNextTaskWidget =
		CreateWidget<UOpenTaskManagerForNextTaskWidget>(GetWorld(), OpenTaskManagerForNextTaskWidgetClass);
	if (!OpenTaskManagerForNextTaskWidget)
	{
		UE_LOG(LogTemp, Error, TEXT("OpenTaskManagerForNextTaskWidget was not create"));
		return;
	}

	OpenTaskManagerForNextTaskWidget->AddToViewport();
}

void UCodeEditorWidget::ShowMainPartOfTheTaskIsReadyWidget() const
{
	if (!MainPartOfTheTaskIsReadyWidgetClass)
	{
		UE_LOG(LogTemp, Error, TEXT("MainPartOfTheTaskIsReadyWidgetClass is not set"));
		return;
	}

	UMainPartOfTheTaskIsReadyWidget* MainPartOfTheTaskIsReadyWidget =
		CreateWidget<UMainPartOfTheTaskIsReadyWidget>(GetWorld(), MainPartOfTheTaskIsReadyWidgetClass);
	if (!MainPartOfTheTaskIsReadyWidget)
	{
		UE_LOG(LogTemp, Error, TEXT("OpenTaskManagerForNextTaskWidget was not create"));
		return;
	}

	MainPartOfTheTaskIsReadyWidget->AddToViewport();
}

void UCodeEditorWidget::OnTimeChanged()
{
	ChangeWorkBtnImage();
}

void UCodeEditorWidget::ChangeWorkBtnImage()
{
	if (WorkBtnImages.Num() <= 1 || !WorkBtnImg)
		return;
	
	int32 NewIndex = CurrentIndex;
	while (NewIndex == CurrentIndex)
		NewIndex = FMath::RandRange(0, WorkBtnImages.Num() - 1);
	
	CurrentIndex = NewIndex;
	WorkBtnImg->SetBrushFromTexture(WorkBtnImages[CurrentIndex], true);
}
