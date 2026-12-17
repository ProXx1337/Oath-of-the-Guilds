#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "OGHUD.generated.h"

UCLASS()
class OATHOFTHEGUILDS_API AOGHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};
