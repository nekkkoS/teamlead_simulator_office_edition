// Fill out your copyright notice in the Description page of Project Settings.


#include "BrowserWidget.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/ContextMenus/Browser/Habr/HabrContextMenu.h"
#include "teamlead_simulator/UI/ContextMenus/Browser/YouTube/YouTubeContextMenu.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

UBrowserWidget::UBrowserWidget(const FObjectInitializer& ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UHabrContextMenu> WBP_HabrContextMenu(
		TEXT("/Game/UI/ContextMenus/Browser/WBP_HabrContextMenu")
	);

	static ConstructorHelpers::FClassFinder<UYouTubeContextMenu> WBP_YouTubeContextMenu(
		TEXT("/Game/UI/ContextMenus/Browser/WBP_YouTubeContextMenu")
	);

	if (WBP_HabrContextMenu.Succeeded())
		HabrContextMenuClass = WBP_HabrContextMenu.Class;

	if (WBP_YouTubeContextMenu.Succeeded())
		YouTubeContextMenuClass = WBP_YouTubeContextMenu.Class;
}

void UBrowserWidget::NativeConstruct()
{
	Super::NativeConstruct();

	HabrButton->OnClicked.AddDynamic(this, &UBrowserWidget::OnHabrButtonClicked);
	YouTubeButton->OnClicked.AddDynamic(this, &UBrowserWidget::OnYouTubeButtonClicked);
}

void UBrowserWidget::NativeDestruct()
{
	HabrButton->OnClicked.RemoveDynamic(this, &UBrowserWidget::OnHabrButtonClicked);
	YouTubeButton->OnClicked.RemoveDynamic(this, &UBrowserWidget::OnYouTubeButtonClicked);
	
	Super::NativeDestruct();
}

void UBrowserWidget::OnHabrButtonClicked()
{
	if (!GetWorld() || !HabrContextMenuClass)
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
	
	UHabrContextMenu* HabrContextMenuWidget = CreateWidget<UHabrContextMenu>(
		GetWorld(), HabrContextMenuClass
		);
	
	if (!HabrContextMenuWidget)
		return;

	double MouseX, MouseY;
	if (!UWidgetLayoutLibrary::GetMousePositionScaledByDPI(PC, MouseX, MouseY))
		return;
	const FVector2D MousePos(MouseX, MouseY);
	const FVector2D Offset(-255.f, -255.f);
	HabrContextMenuWidget->AddToViewport();
	HabrContextMenuWidget->SetPositionInViewport(MousePos + Offset, false);
}

void UBrowserWidget::OnYouTubeButtonClicked()
{
	if (!GetWorld() || !YouTubeContextMenuClass)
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

	UYouTubeContextMenu* YouTubeContextMenuWidget = CreateWidget<UYouTubeContextMenu>(
		GetWorld(), YouTubeContextMenuClass
		);
	
	if (!YouTubeContextMenuWidget)
		return;

	double MouseX, MouseY;
	if (!UWidgetLayoutLibrary::GetMousePositionScaledByDPI(PC, MouseX, MouseY))
		return;
	const FVector2D MousePos(MouseX, MouseY);
	const FVector2D Offset(-255.f, -255.f);
	
	YouTubeContextMenuWidget->AddToViewport();
	YouTubeContextMenuWidget->SetPositionInViewport(MousePos + Offset, false);
}
