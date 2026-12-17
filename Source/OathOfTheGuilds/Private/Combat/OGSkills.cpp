#include "Combat/OGSkills.h"

UOGAshCut::UOGAshCut()
{
    SkillName = FText::FromString(TEXT("Aschehieb"));
    Kind = EOGEffectKind::Damage; Power = 18.0f; EnergyCost = 5.0f; Cooldown = 1.4f; Range = 240.0f;
}

UOGGateBreaker::UOGGateBreaker()
{
    SkillName = FText::FromString(TEXT("Torbrecher"));
    Kind = EOGEffectKind::Damage; Power = 34.0f; EnergyCost = 16.0f; Cooldown = 5.0f; Range = 250.0f;
}

UOGIronPulse::UOGIronPulse()
{
    SkillName = FText::FromString(TEXT("Eisenpuls"));
    Kind = EOGEffectKind::Damage; Power = 24.0f; EnergyCost = 10.0f; Cooldown = 3.0f; Range = 420.0f;
}

UOGEmberDart::UOGEmberDart()
{
    SkillName = FText::FromString(TEXT("Glutpfeil"));
    Kind = EOGEffectKind::Damage; Power = 16.0f; EnergyCost = 7.0f; Cooldown = 1.5f; Range = 1450.0f;
}

UOGCinderLance::UOGCinderLance()
{
    SkillName = FText::FromString(TEXT("Aschenlanze"));
    Kind = EOGEffectKind::Damage; Power = 37.0f; EnergyCost = 20.0f; Cooldown = 5.0f; Range = 1650.0f;
}

UOGNightSpark::UOGNightSpark()
{
    SkillName = FText::FromString(TEXT("Nachtfunke"));
    Kind = EOGEffectKind::Damage; Power = 26.0f; EnergyCost = 12.0f; Cooldown = 3.0f; Range = 1100.0f;
}

UOGBrambleShot::UOGBrambleShot()
{
    SkillName = FText::FromString(TEXT("Dornenbolzen"));
    Kind = EOGEffectKind::Damage; Power = 21.0f; EnergyCost = 9.0f; Cooldown = 2.4f; Range = 1000.0f;
}

UOGMend::UOGMend()
{
    SkillName = FText::FromString(TEXT("Wundnaht"));
    Kind = EOGEffectKind::SelfHeal; Power = 32.0f; EnergyCost = 18.0f; Cooldown = 8.0f; Range = 1.0f;
}

UOGFocus::UOGFocus()
{
    SkillName = FText::FromString(TEXT("Sammlung"));
    Kind = EOGEffectKind::SelfEnergy; Power = 33.0f; EnergyCost = 0.0f; Cooldown = 12.0f; Range = 1.0f;
}

UOGGraveMark::UOGGraveMark()
{
    SkillName = FText::FromString(TEXT("Grabmal"));
    Kind = EOGEffectKind::Damage; Power = 50.0f; EnergyCost = 29.0f; Cooldown = 9.0f; Range = 850.0f;
}

