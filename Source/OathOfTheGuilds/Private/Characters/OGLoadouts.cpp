#include "Characters/OGLoadouts.h"
#include "Combat/OGSkills.h"

TArray<TSubclassOf<UOGAbility>> OGLoadouts::ForClass(EOGClass Class)
{
    if (Class == EOGClass::Emberweaver)
        return {UOGEmberDart::StaticClass(), UOGCinderLance::StaticClass(), UOGNightSpark::StaticClass(), UOGGraveMark::StaticClass(),
                UOGBrambleShot::StaticClass(), UOGIronPulse::StaticClass(), UOGMend::StaticClass(), UOGFocus::StaticClass()};
    return {UOGAshCut::StaticClass(), UOGGateBreaker::StaticClass(), UOGIronPulse::StaticClass(), UOGBrambleShot::StaticClass(),
            UOGEmberDart::StaticClass(), UOGGraveMark::StaticClass(), UOGMend::StaticClass(), UOGFocus::StaticClass()};
}
FString OGLoadouts::Name(EOGClass Class)
{
    return Class == EOGClass::Emberweaver ? TEXT("Glutwirker") : TEXT("Eisenwacht");
}
