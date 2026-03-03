// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HelpTeammateContextMenu.generated.h"

class UTextBlock;
class UButton;
class UImage;
class UCanvasPanel;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSendCallUpWgtInChat, const int32, ChatNumber);
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UHelpTeammateContextMenu : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	//---------------------- Обработчики кликов ----------------------
private:
	UFUNCTION()
	void OnMainBtnClicked();
	
	UFUNCTION()
	void HandleBackgroundBtnClickedFromHUD();

public:
	void SetConnectToChat(const int32 ChatNumber) { NumChatConnected = ChatNumber; }
	FOnSendCallUpWgtInChat OnSendCallUpWgtInChat;

private:
	int32 NumChatConnected = 0;

	
	//---------------------- Вёрстка ----------------------
	
private:
	UPROPERTY(meta = (BindWidget))
	UButton* MainBtn;
};
