// Fill out your copyright notice in the Description page of Project Settings.


#include "ChatWidget.h"

#include "../ChatCardWidget/ChatCardWidget.h"
#include "../ChatInboxCardWidget/ChatInboxCardWidget.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/ScrollBox.h"
#include "Components/Spacer.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/StartGameManager/StartGameManager.h"
#include "teamlead_simulator/Core/Teammate/Teammate.h"
#include "teamlead_simulator/Core/TeammateManager/TeammateManager.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/AppWidgets/Chat/CallUpInChatWidget/CallUpInChatWidget.h"
#include "teamlead_simulator/UI/ContextMenus/Chat/HelpTeammateContextMenu/HelpTeammateContextMenu.h"
#include "teamlead_simulator/UI/ContextMenus/Chat/NothingToChatContextMenu/NothingToChatContextMenu.h"
#include "teamlead_simulator/UI/ContextMenus/Chat/OfflineContextMenu/OfflineContextMenu.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"
#include "teamlead_simulator/UI/HUD/OpenChatWidget/OpenChatWidget.h"

UChatWidget::UChatWidget(const FObjectInitializer& ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UNothingToChatContextMenu> WBP_NothingToChatContextMenu(
		TEXT("/Game/UI/ContextMenus/Chat/WBP_NothingToChatContextMenu")
	);
	if (WBP_NothingToChatContextMenu.Succeeded())
		NothingToChatContextMenuClass = WBP_NothingToChatContextMenu.Class;

	static ConstructorHelpers::FClassFinder<UHelpTeammateContextMenu> WBP_HelpTeammateContextMenu(
		TEXT("/Game/UI/ContextMenus/Chat/WBP_HelpTeammateContextMenu")
	);
	if (WBP_HelpTeammateContextMenu.Succeeded())
		HelpTeammateContextMenuClass = WBP_HelpTeammateContextMenu.Class;

	static ConstructorHelpers::FClassFinder<UOfflineContextMenu> WBP_OfflineContextMenu(
		TEXT("/Game/UI/ContextMenus/Chat/WBP_OfflineContextMenu")
	);
	if (WBP_OfflineContextMenu.Succeeded())
		OfflineContextMenuClass = WBP_OfflineContextMenu.Class;

	static ConstructorHelpers::FClassFinder<UCallUpInChatWidget> WBP_CallUpInChatWidget(
		TEXT("/Game/UI/AppWidgets/Chat/WBP_CallUpInChat")
	);
	if (WBP_CallUpInChatWidget.Succeeded())
		CallUpInChatWidgetClass = WBP_CallUpInChatWidget.Class;
}

void UChatWidget::NativeConstruct()
{
	Super::NativeConstruct();

	const auto* TeammateManager = GetGameInstance()->GetSubsystem<UTeammateManager>();
	check(TeammateManager)

	check(TeammateManager->TeammatesArray.Num() >= 3);

	WBP_ChatInboxCard1->SetChatPartnerName(FText::FromString(TeammateManager->TeammatesArray[0]->GetTeammateName()));
	WBP_ChatInboxCard2->SetChatPartnerName(FText::FromString(TeammateManager->TeammatesArray[1]->GetTeammateName()));
	WBP_ChatInboxCard3->SetChatPartnerName(FText::FromString(TeammateManager->TeammatesArray[2]->GetTeammateName()));

	TeammateManager->TeammatesArray[0]->OnTeammateMessageSent.AddDynamic(this, &UChatWidget::SendMessageToChat1);
	TeammateManager->TeammatesArray[1]->OnTeammateMessageSent.AddDynamic(this, &UChatWidget::SendMessageToChat2);
	TeammateManager->TeammatesArray[2]->OnTeammateMessageSent.AddDynamic(this, &UChatWidget::SendMessageToChat3);

	WBP_ChatInboxCard1->OnChatInboxCardClicked.AddDynamic(this, &UChatWidget::ShowChat1);
	WBP_ChatInboxCard2->OnChatInboxCardClicked.AddDynamic(this, &UChatWidget::ShowChat2);
	WBP_ChatInboxCard3->OnChatInboxCardClicked.AddDynamic(this, &UChatWidget::ShowChat3);

	Chat1Button->OnClicked.AddDynamic(this, &UChatWidget::OnChat1ButtonClicked);
	Chat2Button->OnClicked.AddDynamic(this, &UChatWidget::OnChat2ButtonClicked);
	Chat3Button->OnClicked.AddDynamic(this, &UChatWidget::OnChat3ButtonClicked);

	UTimeManager* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager)
	TimeManager->OnTimeChanged.AddDynamic(this, &UChatWidget::UpdateTeammatesOnlineIndicator);

	UStartGameManager* StartManager = GetGameInstance()->GetSubsystem<UStartGameManager>();
	check(StartManager)
	StartManager->OnTeammatesDataUpdated.AddDynamic(this, &UChatWidget::UpdateChatPartnerNames);
}

void UChatWidget::ShowChat1()
{
	const auto* TeammateManager = GetGameInstance()->GetSubsystem<UTeammateManager>();
	if (!TeammateManager)
		return;

	const auto* Teammate = TeammateManager->TeammatesArray[0];

	CurrentPartnerNameText->SetText(FText::FromString(Teammate->GetTeammateName()));
	CurrentChatPartnerOnlineIndicatorImage->SetVisibility(ESlateVisibility::Visible);

	const FString SkillsString = FormatSkills(Teammate->GetSkills());
	CurrentPartnerSkillNamesText->SetText(FText::FromString(SkillsString));
	
	SetActiveChat(ChatScrollBox1, Chat1Button);
	CurrentActiveChat = 1;
	WBP_ChatInboxCard1->SetUnreadMessagesCounter(0);
	UpdateGlobalUnreadCount();
}

void UChatWidget::ShowChat2()
{
	const auto* TeammateManager = GetGameInstance()->GetSubsystem<UTeammateManager>();
	if (!TeammateManager)
		return;

	const auto* Teammate = TeammateManager->TeammatesArray[1];

	CurrentPartnerNameText->SetText(FText::FromString(Teammate->GetTeammateName()));
	CurrentChatPartnerOnlineIndicatorImage->SetVisibility(ESlateVisibility::Visible);

	const FString SkillsString = FormatSkills(Teammate->GetSkills());
	CurrentPartnerSkillNamesText->SetText(FText::FromString(SkillsString));
	
	SetActiveChat(ChatScrollBox2, Chat2Button);
	CurrentActiveChat = 2;
	WBP_ChatInboxCard2->SetUnreadMessagesCounter(0);
	UpdateGlobalUnreadCount();
}

void UChatWidget::ShowChat3()
{
	const auto* TeammateManager = GetGameInstance()->GetSubsystem<UTeammateManager>();
	if (!TeammateManager)
		return;

	const auto* Teammate = TeammateManager->TeammatesArray[2];

	CurrentPartnerNameText->SetText(FText::FromString(Teammate->GetTeammateName()));
	CurrentChatPartnerOnlineIndicatorImage->SetVisibility(ESlateVisibility::Visible);

	const FString SkillsString = FormatSkills(Teammate->GetSkills());
	CurrentPartnerSkillNamesText->SetText(FText::FromString(SkillsString));
	
	SetActiveChat(ChatScrollBox3, Chat3Button);
	CurrentActiveChat = 3;
	WBP_ChatInboxCard3->SetUnreadMessagesCounter(0);
	UpdateGlobalUnreadCount();
}

void UChatWidget::SetActiveChat(UScrollBox* ScrollBoxToShow, UButton* ChatButtonToShow) const
{
	ChatScrollBox1->SetVisibility(ESlateVisibility::Collapsed);
	ChatScrollBox2->SetVisibility(ESlateVisibility::Collapsed);
	ChatScrollBox3->SetVisibility(ESlateVisibility::Collapsed);

	Chat1Button->SetVisibility(ESlateVisibility::Hidden);
	Chat2Button->SetVisibility(ESlateVisibility::Hidden);
	Chat3Button->SetVisibility(ESlateVisibility::Hidden);
	
	ScrollBoxToShow->SetVisibility(ESlateVisibility::Visible);
	ChatButtonToShow->SetVisibility(ESlateVisibility::Visible);
}

FString UChatWidget::FormatSkills(const TArray<EProgrammerSkillName>& Skills) const
{
	TArray<FString> SkillStrings;
	const UEnum* EnumPtr = StaticEnum<EProgrammerSkillName>();

	for (const EProgrammerSkillName& Skill : Skills)
	{
		if (EnumPtr)
			SkillStrings.Add(EnumPtr->GetDisplayNameTextByValue(static_cast<int64>(Skill)).ToString());
	}

	FString Result = FString::Join(SkillStrings, TEXT(", "));
	return FString::Printf(TEXT("[%s]"), *Result);
}

void UChatWidget::UpdateTeammatesOnlineIndicator()
{
	const auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	if (!TimeManager)
		return;

	const int32 CurrentGameHour = TimeManager->GetCurrentHour();
	const FLinearColor DayColor = FLinearColor::FromSRGBColor(FColor::FromHex(TEXT("2BAC76FF")));
	const FLinearColor NightColor = FLinearColor::FromSRGBColor(FColor::FromHex(TEXT("FF6161FF")));
	if (CurrentGameHour >= 18 || CurrentGameHour < 8 || TimeManager->IsWeekend())
	{
		CurrentChatPartnerOnlineIndicatorImage->SetColorAndOpacity(NightColor);
		WBP_ChatInboxCard1->OnlineIndicatorImage->SetColorAndOpacity(NightColor);
		WBP_ChatInboxCard2->OnlineIndicatorImage->SetColorAndOpacity(NightColor);
		WBP_ChatInboxCard3->OnlineIndicatorImage->SetColorAndOpacity(NightColor);
	}
	else
	{
		CurrentChatPartnerOnlineIndicatorImage->SetColorAndOpacity(DayColor);
		WBP_ChatInboxCard1->OnlineIndicatorImage->SetColorAndOpacity(DayColor);
		WBP_ChatInboxCard2->OnlineIndicatorImage->SetColorAndOpacity(DayColor);
		WBP_ChatInboxCard3->OnlineIndicatorImage->SetColorAndOpacity(DayColor);
	}
}

void UChatWidget::UpdateChatPartnerNames()
{
	const auto* TeammateManager = GetGameInstance()->GetSubsystem<UTeammateManager>();
	check(TeammateManager)
	
	WBP_ChatInboxCard1->SetChatPartnerName(FText::FromString(TeammateManager->TeammatesArray[0]->GetTeammateName()));
	WBP_ChatInboxCard2->SetChatPartnerName(FText::FromString(TeammateManager->TeammatesArray[1]->GetTeammateName()));
	WBP_ChatInboxCard3->SetChatPartnerName(FText::FromString(TeammateManager->TeammatesArray[2]->GetTeammateName()));
}

void UChatWidget::ConnectTeammateToChatAgain()
{
	const auto* TeammateManager = GetGameInstance()->GetSubsystem<UTeammateManager>();
	check(TeammateManager)
	check(TeammateManager->TeammatesArray.Num() >= 3);

	TeammateManager->TeammatesArray[0]->OnTeammateMessageSent.RemoveDynamic(this, &UChatWidget::SendMessageToChat1);
	TeammateManager->TeammatesArray[1]->OnTeammateMessageSent.RemoveDynamic(this, &UChatWidget::SendMessageToChat2);
	TeammateManager->TeammatesArray[2]->OnTeammateMessageSent.RemoveDynamic(this, &UChatWidget::SendMessageToChat3);

	WBP_ChatInboxCard1->SetChatPartnerName(FText::FromString(TeammateManager->TeammatesArray[0]->GetTeammateName()));
	WBP_ChatInboxCard2->SetChatPartnerName(FText::FromString(TeammateManager->TeammatesArray[1]->GetTeammateName()));
	WBP_ChatInboxCard3->SetChatPartnerName(FText::FromString(TeammateManager->TeammatesArray[2]->GetTeammateName()));

	TeammateManager->TeammatesArray[0]->OnTeammateMessageSent.AddDynamic(this, &UChatWidget::SendMessageToChat1);
	TeammateManager->TeammatesArray[1]->OnTeammateMessageSent.AddDynamic(this, &UChatWidget::SendMessageToChat2);
	TeammateManager->TeammatesArray[2]->OnTeammateMessageSent.AddDynamic(this, &UChatWidget::SendMessageToChat3);
}

void UChatWidget::SendMessageToChat1(UTexture2D* Avatar, const FText& SenderName, const FText& Time,
                                     const FText& Message)
{
	UChatCardWidget* NewMessageWidget = CreateWidget<UChatCardWidget>(this, ChatCardWidgetClass);
	if (!NewMessageWidget)
		return;

	NewMessageWidget->ChatPartnerNameText->SetText(SenderName);
	NewMessageWidget->MessageTimeText->SetText(Time);
	NewMessageWidget->MessageText->SetText(Message);
	
	FSlateBrush Brush;
	Brush.SetResourceObject(Avatar);
	Brush.ImageSize = FVector2D(64.f, 64.f);
	NewMessageWidget->ChatPartnerAvatarImage->SetBrush(Brush);

	ChatVerticalBox1->AddChild(NewMessageWidget);
	ChatScrollBox1->ScrollToEnd();

	if (CurrentActiveChat == 1)
		WBP_ChatInboxCard1->SetUnreadMessagesCounter(0);
	else
		WBP_ChatInboxCard1->SetUnreadMessagesCounter(WBP_ChatInboxCard1->GetUnreadMessagesCounter() + 1);

	UpdateGlobalUnreadCount();
}

void UChatWidget::SendMessageToChat2(UTexture2D* Avatar, const FText& SenderName, const FText& Time,
	const FText& Message)
{
	UChatCardWidget* NewMessageWidget = CreateWidget<UChatCardWidget>(this, ChatCardWidgetClass);
	if (!NewMessageWidget)
		return;

	NewMessageWidget->ChatPartnerNameText->SetText(SenderName);
	NewMessageWidget->MessageTimeText->SetText(Time);
	NewMessageWidget->MessageText->SetText(Message);

	FSlateBrush Brush;
	Brush.SetResourceObject(Avatar);
	Brush.ImageSize = FVector2D(64.f, 64.f);
	NewMessageWidget->ChatPartnerAvatarImage->SetBrush(Brush);

	ChatVerticalBox2->AddChild(NewMessageWidget);
	ChatScrollBox2->ScrollToEnd();

	if (CurrentActiveChat == 2)
		WBP_ChatInboxCard2->SetUnreadMessagesCounter(0);
	else
		WBP_ChatInboxCard2->SetUnreadMessagesCounter(WBP_ChatInboxCard2->GetUnreadMessagesCounter() + 1);

	UpdateGlobalUnreadCount();
}

void UChatWidget::SendMessageToChat3(UTexture2D* Avatar, const FText& SenderName, const FText& Time,
	const FText& Message)
{
	UChatCardWidget* NewMessageWidget = CreateWidget<UChatCardWidget>(this, ChatCardWidgetClass);
	if (!NewMessageWidget)
		return;

	NewMessageWidget->ChatPartnerNameText->SetText(SenderName);
	NewMessageWidget->MessageTimeText->SetText(Time);
	NewMessageWidget->MessageText->SetText(Message);

	FSlateBrush Brush;
	Brush.SetResourceObject(Avatar);
	Brush.ImageSize = FVector2D(64.f, 64.f);
	NewMessageWidget->ChatPartnerAvatarImage->SetBrush(Brush);

	ChatVerticalBox3->AddChild(NewMessageWidget);
	ChatScrollBox3->ScrollToEnd();

	if (CurrentActiveChat == 3)
		WBP_ChatInboxCard3->SetUnreadMessagesCounter(0);
	else
		WBP_ChatInboxCard3->SetUnreadMessagesCounter(WBP_ChatInboxCard3->GetUnreadMessagesCounter() + 1);

	UpdateGlobalUnreadCount();
}

void UChatWidget::OnChat1ButtonClicked()
{
	if (!NothingToChatContextMenuClass || !HelpTeammateContextMenuClass || !OfflineContextMenuClass)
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

	const auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	if (!TimeManager)
		return;

	double MouseX, MouseY;
	if (!UWidgetLayoutLibrary::GetMousePositionScaledByDPI(PC, MouseX, MouseY))
		return;
	const FVector2D MousePos(MouseX, MouseY);
	const FVector2D Offset(-255.f, -155.f);
	
	if (const int32 CurrentGameHour = TimeManager->GetCurrentHour(); CurrentGameHour >= 18 || CurrentGameHour < 8
		|| TimeManager->IsWeekend())
	{
		UOfflineContextMenu* OfflineContextMenuWidget = CreateWidget<UOfflineContextMenu>(
		GetWorld(), OfflineContextMenuClass
		);
	
		if (!OfflineContextMenuWidget)
			return;
		OfflineContextMenuWidget->AddToViewport();
		OfflineContextMenuWidget->SetPositionInViewport(MousePos + Offset, false);
		return;
	}
	
	const auto* TeammateManager = GetGameInstance()->GetSubsystem<UTeammateManager>();
	if (!TeammateManager)
		return;
	
	const auto* Teammate = TeammateManager->TeammatesArray[0];
	if (!Teammate)
		return;

	if (const UTask* Task = Teammate->GetCurrentTask(); Task != nullptr && Task->GetDeveloperStuckHours() > 0)
	{
		UHelpTeammateContextMenu* HelpTeammateContextMenuWidget = CreateWidget<UHelpTeammateContextMenu>(
		GetWorld(), HelpTeammateContextMenuClass
		);
	
		if (!HelpTeammateContextMenuWidget)
			return;
		HelpTeammateContextMenuWidget->SetConnectToChat(1);
		HelpTeammateContextMenuWidget->OnSendCallUpWgtInChat.AddDynamic(this, &UChatWidget::SendCallUpWidgetToChat);
		HelpTeammateContextMenuWidget->AddToViewport();
		HelpTeammateContextMenuWidget->SetPositionInViewport(MousePos + Offset, false);
	}
	else
	{
		UNothingToChatContextMenu* NothingToChatContextMenuWidget = CreateWidget<UNothingToChatContextMenu>(
		GetWorld(), NothingToChatContextMenuClass
		);
	
		if (!NothingToChatContextMenuWidget)
			return;
		NothingToChatContextMenuWidget->AddToViewport();
		NothingToChatContextMenuWidget->SetPositionInViewport(MousePos + Offset, false);
	}
}

void UChatWidget::OnChat2ButtonClicked()
{
	if (!NothingToChatContextMenuClass || !HelpTeammateContextMenuClass || !OfflineContextMenuClass)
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

	const UTimeManager* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	if (!TimeManager)
		return;

	double MouseX, MouseY;
	if (!UWidgetLayoutLibrary::GetMousePositionScaledByDPI(PC, MouseX, MouseY))
		return;
	const FVector2D MousePos(MouseX, MouseY);
	const FVector2D Offset(-255.f, -155.f);

	if (const int32 CurrentGameHour = TimeManager->GetCurrentHour(); CurrentGameHour >= 18 || CurrentGameHour < 8)
	{
		UOfflineContextMenu* OfflineContextMenuWidget = CreateWidget<UOfflineContextMenu>(
		GetWorld(), OfflineContextMenuClass
		);
	
		if (!OfflineContextMenuWidget)
			return;
		OfflineContextMenuWidget->AddToViewport();
		OfflineContextMenuWidget->SetPositionInViewport(MousePos + Offset, false);
		return;
	}
	
	const UTeammateManager* TeammateManager = GetGameInstance()->GetSubsystem<UTeammateManager>();
	if (!TeammateManager)
		return;
	
	const UTeammate* Teammate = TeammateManager->TeammatesArray[1];
	if (!Teammate)
		return;
	
	if (const UTask* Task = Teammate->GetCurrentTask(); Task != nullptr && Task->GetDeveloperStuckHours() > 0)
	{
		UHelpTeammateContextMenu* HelpTeammateContextMenuWidget = CreateWidget<UHelpTeammateContextMenu>(
		GetWorld(), HelpTeammateContextMenuClass
		);
	
		if (!HelpTeammateContextMenuWidget)
			return;
		HelpTeammateContextMenuWidget->SetConnectToChat(2);
		HelpTeammateContextMenuWidget->OnSendCallUpWgtInChat.AddDynamic(this, &UChatWidget::SendCallUpWidgetToChat);
		HelpTeammateContextMenuWidget->AddToViewport();
		HelpTeammateContextMenuWidget->SetPositionInViewport(MousePos + Offset, false);
	}
	else
	{
		UNothingToChatContextMenu* NothingToChatContextMenuWidget = CreateWidget<UNothingToChatContextMenu>(
		GetWorld(), NothingToChatContextMenuClass
		);
	
		if (!NothingToChatContextMenuWidget)
			return;
	
		NothingToChatContextMenuWidget->AddToViewport();
		NothingToChatContextMenuWidget->SetPositionInViewport(MousePos + Offset, false);
	}
}

void UChatWidget::OnChat3ButtonClicked()
{
	if (!NothingToChatContextMenuClass || !HelpTeammateContextMenuClass || !OfflineContextMenuClass)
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

	const auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	if (!TimeManager)
		return;

	double MouseX, MouseY;
	if (!UWidgetLayoutLibrary::GetMousePositionScaledByDPI(PC, MouseX, MouseY))
		return;
	const FVector2D MousePos(MouseX, MouseY);
	const FVector2D Offset(-255.f, -155.f);

	if (const int32 CurrentGameHour = TimeManager->GetCurrentHour(); CurrentGameHour >= 18 || CurrentGameHour < 8)
	{
		UOfflineContextMenu* OfflineContextMenuWidget = CreateWidget<UOfflineContextMenu>(
		GetWorld(), OfflineContextMenuClass
		);
	
		if (!OfflineContextMenuWidget)
			return;
		OfflineContextMenuWidget->AddToViewport();
		OfflineContextMenuWidget->SetPositionInViewport(MousePos + Offset, false);
		return;
	}

	const auto* TeammateManager = GetGameInstance()->GetSubsystem<UTeammateManager>();
	if (!TeammateManager)
		return;
	
	const auto* Teammate = TeammateManager->TeammatesArray[2];
	if (!Teammate)
		return;
	
	if (const UTask* Task = Teammate->GetCurrentTask(); Task != nullptr && Task->GetDeveloperStuckHours() > 0)
	{
		UHelpTeammateContextMenu* HelpTeammateContextMenuWidget = CreateWidget<UHelpTeammateContextMenu>(
		GetWorld(), HelpTeammateContextMenuClass
		);
	
		if (!HelpTeammateContextMenuWidget)
			return;
		HelpTeammateContextMenuWidget->OnSendCallUpWgtInChat.AddDynamic(this, &UChatWidget::SendCallUpWidgetToChat);
		HelpTeammateContextMenuWidget->SetConnectToChat(3);
		HelpTeammateContextMenuWidget->AddToViewport();
		HelpTeammateContextMenuWidget->SetPositionInViewport(MousePos + Offset, false);
	}
	else
	{
		UNothingToChatContextMenu* NothingToChatContextMenuWidget = CreateWidget<UNothingToChatContextMenu>(
		GetWorld(), NothingToChatContextMenuClass
		);
	
		if (!NothingToChatContextMenuWidget)
			return;
		NothingToChatContextMenuWidget->AddToViewport();
		NothingToChatContextMenuWidget->SetPositionInViewport(MousePos + Offset, false);
	}
}

void UChatWidget::SendCallUpWidgetToChat(const int32 ChatNumber)
{
	UCallUpInChatWidget* CallUpInChatWidget = CreateWidget<UCallUpInChatWidget>(
	GetWorld(), CallUpInChatWidgetClass
	);

	if (!CallUpInChatWidget)
		return;
	
	switch (ChatNumber)
	{
	case 1:
		ChatVerticalBox1->AddChild(CallUpInChatWidget);
		ChatScrollBox1->ScrollToEnd();
		break;
	case 2:
		ChatVerticalBox2->AddChild(CallUpInChatWidget);
		ChatScrollBox2->ScrollToEnd();
		break;
	case 3:
		ChatVerticalBox3->AddChild(CallUpInChatWidget);
		ChatScrollBox3->ScrollToEnd();
		break;
	default:
		UE_LOG(LogTemp, Error, TEXT("Invalid ChatNumber: %d"), ChatNumber);
		break;
	}
}

void UChatWidget::ClearChatHistory() const
{
	ClearVerticalBoxExceptSpacer(ChatVerticalBox1);
	ClearVerticalBoxExceptSpacer(ChatVerticalBox2);
	ClearVerticalBoxExceptSpacer(ChatVerticalBox3);
}

void UChatWidget::UpdateGlobalUnreadCount()
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget || !HUDWidget->WBP_OpenChat)
		return;

	TotalUnreadMessagesCount = 
		WBP_ChatInboxCard1->GetUnreadMessagesCounter() +
		WBP_ChatInboxCard2->GetUnreadMessagesCounter() +
		WBP_ChatInboxCard3->GetUnreadMessagesCounter();

	HUDWidget->WBP_OpenChat->SetUnreadCount(TotalUnreadMessagesCount);
}

void UChatWidget::ClearVerticalBoxExceptSpacer(UVerticalBox* Box)
{
	if (!Box)
		return;

	for (int32 i = Box->GetChildrenCount() - 1; i >= 0; --i)
	{
		if (!Cast<USpacer>(Box->GetChildAt(i)))
			Box->RemoveChildAt(i);
	}
}
