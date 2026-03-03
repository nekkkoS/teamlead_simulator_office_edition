// Fill out your copyright notice in the Description page of Project Settings.


#include "RowWidget.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/Task/Task.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/Teammate/Teammate.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/ContextMenus/TaskManager/GoToCodeEditor/GoToCodeEditorContextMenu.h"
#include "teamlead_simulator/UI/ContextMenus/TaskManager/ProgrammerIsWorkingOnThisTask/ProgrammerIsWorkingOnThisTaskContextMenu.h"
#include "teamlead_simulator/UI/ContextMenus/TaskManager/TakeItToWork/TakeItToWorkContextMenu.h"
#include "teamlead_simulator/UI/ContextMenus/TaskManager/TaskDeployed/TaskDeployedContextMenu.h"
#include "teamlead_simulator/UI/ContextMenus/TaskManager/TaskHasNotYetTakenUp/TaskHasNotYetTakenUpContextMenu.h"
#include "teamlead_simulator/UI/ContextMenus/TaskManager/TransferredToQA/TransferredToQAContextMenu.h"
#include "teamlead_simulator/UI/ContextMenus/TaskManager/WaitingForReview/WaitingForReviewContextMenu.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

URowWidget::URowWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UGoToCodeEditorContextMenu> WBP_GoToCodeEditorContextMenu(
		TEXT("/Game/UI/ContextMenus/TaskManager/WBP_GoToCodeEditorContextMenu")
	);
	check(WBP_GoToCodeEditorContextMenu.Succeeded());
	if (WBP_GoToCodeEditorContextMenu.Succeeded())
		GoToCodeEditorContextMenuClass = WBP_GoToCodeEditorContextMenu.Class;
	

	static ConstructorHelpers::FClassFinder<UProgrammerIsWorkingOnThisTaskContextMenu> WBP_ProgrammerIsWorkingOnThisTaskContextMenu(
		TEXT("/Game/UI/ContextMenus/TaskManager/WBP_ProgrammerIsWorkingOnThisTaskContextMenu")
	);
	check(WBP_ProgrammerIsWorkingOnThisTaskContextMenu.Succeeded());
	if (WBP_ProgrammerIsWorkingOnThisTaskContextMenu.Succeeded())
		ProgrammerIsWorkingOnThisTaskContextMenuClass = WBP_ProgrammerIsWorkingOnThisTaskContextMenu.Class;

	
	static ConstructorHelpers::FClassFinder<UTakeItToWorkContextMenu> WBP_TakeItToWorkContextMenu(
		TEXT("/Game/UI/ContextMenus/TaskManager/WBP_TakeItToWorkContextMenu")
	);
	check(WBP_TakeItToWorkContextMenu.Succeeded());
	if (WBP_TakeItToWorkContextMenu.Succeeded())
		TakeItToWorkContextMenuClass = WBP_TakeItToWorkContextMenu.Class;

	
	static ConstructorHelpers::FClassFinder<UTaskDeployedContextMenu> WBP_TaskDeployedContextMenu(
		TEXT("/Game/UI/ContextMenus/TaskManager/WBP_TaskDeployedContextMenu")
	);
	check(WBP_TaskDeployedContextMenu.Succeeded());
	if (WBP_TaskDeployedContextMenu.Succeeded())
		TaskDeployedContextMenuClass = WBP_TaskDeployedContextMenu.Class;


	static ConstructorHelpers::FClassFinder<UTaskHasNotYetTakenUpContextMenu> TaskHasNotYetTakenUpContextMenu(
		TEXT("/Game/UI/ContextMenus/TaskManager/WBP_TaskHasNotYetTakenUpContextMenu")
	);
	check(TaskHasNotYetTakenUpContextMenu.Succeeded());
	if (TaskHasNotYetTakenUpContextMenu.Succeeded())
		TaskHasNotYetTakenUpContextMenuClass = TaskHasNotYetTakenUpContextMenu.Class;


	static ConstructorHelpers::FClassFinder<UTransferredToQAContextMenu> TransferredToQAContextMenu(
		TEXT("/Game/UI/ContextMenus/TaskManager/WBP_TransferredToQAContextMenu")
	);
	check(TransferredToQAContextMenu.Succeeded());
	if (TransferredToQAContextMenu.Succeeded())
		TransferredToQAContextMenuClass = TransferredToQAContextMenu.Class;


	static ConstructorHelpers::FClassFinder<UWaitingForReviewContextMenu> WaitingForReviewContextMenu(
		TEXT("/Game/UI/ContextMenus/TaskManager/WBP_WaitingForReviewContextMenu")
	);
	check(WaitingForReviewContextMenu.Succeeded());
	if (WaitingForReviewContextMenu.Succeeded())
		WaitingForReviewContextMenuClass = WaitingForReviewContextMenu.Class;
}

void URowWidget::NativeConstruct()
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

	MainBtn->OnClicked.AddDynamic(this, &URowWidget::MainBtnClicked);
}

void URowWidget::SetData(const FRowData& InData)
{
	SetTitleText(InData.Title);
	SetStatusText(InData.Status);
	SetAssigneeText(InData.Assignee);
	SetEstimateText(InData.Estimate);
	SetTimeSpentText(InData.TimeSpent);
	
	RowData = InData;
}

void URowWidget::SetTitleText(const FString& NewText) const
{
	if (TitleText)
		TitleText->SetText(FText::FromString(NewText));
}

void URowWidget::SetStatusText(const FString& NewText) const
{
	if (!StatusText || !StatusImage)
		return;

	StatusText->SetText(FText::FromString(NewText));

	FLinearColor Color = FLinearColor::Black;
	if (NewText == TEXT("Новое"))
	{
		Color = FLinearColor(FColor::FromHex(TEXT("#179AEB")));
	}
	else if (NewText == TEXT("В работе"))
	{
		Color = FLinearColor(FColor::FromHex(TEXT("#2CE1F2")));
	}
	else if (NewText == TEXT("Отдано на ревью"))
	{
		Color = FLinearColor(FColor::FromHex(TEXT("#009688")));
	}
	else if (NewText == TEXT("Тестируется"))
	{
		Color = FLinearColor(FColor::FromHex(TEXT("#FFEB3B")));
	}
	else if (NewText == TEXT("Возврат"))
	{
		Color = FLinearColor(FColor::FromHex(TEXT("#FFAF7AFF")));
	}
	else if (NewText == TEXT("Завершено"))
	{
		Color = FLinearColor(FColor::FromHex(TEXT("#80F048")));
	}
	else if (NewText == TEXT("Крит. ошибка"))
	{
		Color = FLinearColor(FColor::FromHex(TEXT("#EB1717")));
	}

	StatusImage->SetColorAndOpacity(Color);
}

void URowWidget::SetAssigneeText(const FString& NewText) const
{
	if (AssigneeText)
		AssigneeText->SetText(FText::FromString(NewText));
}

void URowWidget::SetEstimateText(const FString& NewText) const
{
	if (EstimateText)
		EstimateText->SetText(FText::FromString(NewText));
}

void URowWidget::SetTimeSpentText(const FString& NewText) const
{
	if (TimeSpentText)
		TimeSpentText->SetText(FText::FromString(NewText));
}

void URowWidget::MainBtnClicked()
{
	UTeamLeadSubsystem* TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>();
	if (!TeamLead)
		return;
	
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
	
	double MouseX, MouseY;
	if (!UWidgetLayoutLibrary::GetMousePositionScaledByDPI(PC, MouseX, MouseY))
		return;
	const FVector2D MousePos(MouseX, MouseY);
	FVector2D Offset(-255.f, -155.f);
	
	if (TaskForThisWidget->GetStatus() == ETaskStatus::New)
	{
		if (TeamLead->IsAvailable())
		{
			UTakeItToWorkContextMenu* ContextMenu = CreateWidget<UTakeItToWorkContextMenu>(GetWorld(), TakeItToWorkContextMenuClass);
			if (!ContextMenu)
				return;
			ContextMenu->SetTask(TaskForThisWidget);
			ContextMenu->AddToViewport();
			ContextMenu->SetPositionInViewport(MousePos + Offset, false);
		}
		else
		{
			UUserWidget* ContextMenu = CreateWidget<UUserWidget>(GetWorld(), TaskHasNotYetTakenUpContextMenuClass);
			if (!ContextMenu)
				return;
			ContextMenu->AddToViewport();
			ContextMenu->SetPositionInViewport(MousePos + Offset, false);
		}
	}
	else if (TaskForThisWidget->GetStatus() == ETaskStatus::InDevelopment)
	{
		if (TaskForThisWidget->GetIsTeamLeadResponsible())
		{
			UUserWidget* ContextMenu = CreateWidget<UUserWidget>(GetWorld(), GoToCodeEditorContextMenuClass);
			if (!ContextMenu)
				return;
			ContextMenu->AddToViewport();
			ContextMenu->SetPositionInViewport(MousePos + Offset, false);
		}
		else
		{
			auto* ContextMenu = CreateWidget<UProgrammerIsWorkingOnThisTaskContextMenu>(
				GetWorld(), ProgrammerIsWorkingOnThisTaskContextMenuClass);
			if (!ContextMenu)
				return;

			ContextMenu->SetResponsibleProgrammerName(TaskForThisWidget->GetResponsibleProgrammer()->GetTeammateName());
			ContextMenu->AddToViewport();
			ContextMenu->SetPositionInViewport(MousePos + Offset, false);
		}
	}
	else if (TaskForThisWidget->GetStatus() == ETaskStatus::InReview)
	{
		UUserWidget* ContextMenu = CreateWidget<UUserWidget>(GetWorld(), WaitingForReviewContextMenuClass);
		if (!ContextMenu)
			return;
		ContextMenu->AddToViewport();
		ContextMenu->SetPositionInViewport(MousePos + Offset, false);
	}
	else if (TaskForThisWidget->GetStatus() == ETaskStatus::InTesting)
	{
		UUserWidget* ContextMenu = CreateWidget<UUserWidget>(GetWorld(), TransferredToQAContextMenuClass);
		if (!ContextMenu)
			return;
		ContextMenu->AddToViewport();
		Offset = {-305.f, -305.f};
		ContextMenu->SetPositionInViewport(MousePos + Offset, false);
	}
	else if (TaskForThisWidget->GetStatus() == ETaskStatus::InProduction)
	{
		UUserWidget* ContextMenu = CreateWidget<UUserWidget>(GetWorld(), TaskDeployedContextMenuClass);
		if (!ContextMenu)
			return;
		ContextMenu->AddToViewport();
		ContextMenu->SetPositionInViewport(MousePos + Offset, false);
	}
}