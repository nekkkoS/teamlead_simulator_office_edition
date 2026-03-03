// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "teamlead_simulator/UI/AppWidgets/AppWidgetBase/AppWidgetBase.h"
#include "ChatWidget.generated.h"

class USpacer;
enum class EProgrammerSkillName : uint8;
class UCallUpInChatWidget;
class UOfflineContextMenu;
class UHelpTeammateContextMenu;
class UNothingToChatContextMenu;
class UChatCardWidget;
struct FTeammateSkill;
class UScrollBox;
class UVerticalBox;
class UChatInboxCardWidget;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UChatWidget : public UAppWidgetBase
{
	GENERATED_BODY()

protected:
	explicit UChatWidget(const FObjectInitializer& ObjectInitializer);
	virtual void NativeConstruct() override;
	
	
	//------------ Функционал и оформление чата ------------
private:
	UFUNCTION()
	void ShowChat1();

	UFUNCTION()
	void ShowChat2();

	UFUNCTION()
	void ShowChat3();

	UFUNCTION()
	void SetActiveChat(UScrollBox* ScrollBoxToShow, UButton* ChatButtonToShow) const;

	FString FormatSkills(const TArray<EProgrammerSkillName>& Skills) const;

	UFUNCTION()
	void UpdateTeammatesOnlineIndicator();

	UFUNCTION()
	void UpdateChatPartnerNames();

	
	//------------ Сообщения ------------

public:
	void ConnectTeammateToChatAgain();
	
	UFUNCTION()
	void SendMessageToChat1(UTexture2D* Avatar, const FText& SenderName, const FText& Time, const FText& Message);

	UFUNCTION()
	void SendMessageToChat2(UTexture2D* Avatar, const FText& SenderName, const FText& Time, const FText& Message);

	UFUNCTION()
	void SendMessageToChat3(UTexture2D* Avatar, const FText& SenderName, const FText& Time, const FText& Message);
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUserWidget> ChatCardWidgetClass;

	UFUNCTION()
	void OnChat1ButtonClicked();

	UFUNCTION()
	void OnChat2ButtonClicked();

	UFUNCTION()
	void OnChat3ButtonClicked();

	UPROPERTY()
	TSubclassOf<UNothingToChatContextMenu> NothingToChatContextMenuClass;

	UPROPERTY()
	TSubclassOf<UHelpTeammateContextMenu> HelpTeammateContextMenuClass;

	UPROPERTY()
	TSubclassOf<UOfflineContextMenu> OfflineContextMenuClass;

	UFUNCTION()
	void SendCallUpWidgetToChat(const int32 ChatNumber);

	UPROPERTY()
	TSubclassOf<UCallUpInChatWidget> CallUpInChatWidgetClass;

	void ClearChatHistory() const;

private:
	// Номер активного чата
	// 0 — ни один чат не активен, 1,2,3 — соответствующие чаты
	int32 CurrentActiveChat = 0;
	void UpdateGlobalUnreadCount();
	int32 TotalUnreadMessagesCount = 0;
	static void ClearVerticalBoxExceptSpacer(UVerticalBox* Box);
	
	//------------ Layout ------------

private:
	UPROPERTY(meta = (BindWidget))
	UVerticalBox* ChatsVerticalBox;

public:
	UPROPERTY(meta = (BindWidget))
	UChatInboxCardWidget* WBP_ChatInboxCard1;

	UPROPERTY(meta = (BindWidget))
	UChatInboxCardWidget* WBP_ChatInboxCard2;

	UPROPERTY(meta = (BindWidget))
	UChatInboxCardWidget* WBP_ChatInboxCard3;

private:
	UPROPERTY(meta = (BindWidget))
	UImage* CurrentChatPartnerOnlineIndicatorImage;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* CurrentPartnerNameText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* CurrentPartnerSkillNamesText;

	UPROPERTY(meta = (BindWidget))
	UScrollBox* ChatScrollBox1;

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* ChatVerticalBox1;

	UPROPERTY(meta = (BindWidget))
	USpacer* Chat1Spacer;

	UPROPERTY(meta = (BindWidget))
	UScrollBox* ChatScrollBox2;

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* ChatVerticalBox2;

	UPROPERTY(meta = (BindWidget))
	USpacer* Chat2Spacer;

	UPROPERTY(meta = (BindWidget))
	UScrollBox* ChatScrollBox3;

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* ChatVerticalBox3;

	UPROPERTY(meta = (BindWidget))
	USpacer* Chat3Spacer;

	UPROPERTY(meta = (BindWidget))
	UButton* Chat1Button;

	UPROPERTY(meta = (BindWidget))
	UButton* Chat2Button;

	UPROPERTY(meta = (BindWidget))
	UButton* Chat3Button;
};
