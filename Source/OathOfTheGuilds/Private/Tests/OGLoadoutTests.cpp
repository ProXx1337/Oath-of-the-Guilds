#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Characters/OGLoadouts.h"
#include "Combat/OGAttributes.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FOGLoadoutTest, "OathOfTheGuilds.Combat.Loadouts",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FOGLoadoutTest::RunTest(const FString& Parameters)
{
    for (EOGClass Class : {EOGClass::Ironward, EOGClass::Emberweaver})
    {
        const auto Skills = OGLoadouts::ForClass(Class);
        TestEqual(TEXT("Eight slots"), Skills.Num(), 8);
        TSet<UClass*> Unique;
        bool bHeal=false, bEnergy=false, bDamage=false;
        for (const auto& SkillClass : Skills)
        {
            if (!TestNotNull(TEXT("Skill class"), SkillClass.Get())) continue;
            Unique.Add(SkillClass.Get());
            const UOGAbility* Skill=SkillClass->GetDefaultObject<UOGAbility>();
            TestFalse(TEXT("Display name"),Skill->SkillName.IsEmpty());
            TestTrue(TEXT("Positive cooldown"),Skill->Cooldown>0.f);
            TestTrue(TEXT("Nonnegative energy cost"),Skill->EnergyCost>=0.f);
            TestTrue(TEXT("Positive power"),Skill->Power>0.f);
            bHeal |= Skill->Kind==EOGEffectKind::SelfHeal;
            bEnergy |= Skill->Kind==EOGEffectKind::SelfEnergy;
            bDamage |= Skill->Kind==EOGEffectKind::Damage;
        }
        TestEqual(TEXT("No duplicate slots"),Unique.Num(),8);
        TestTrue(TEXT("Damage and sustain present"),bHeal && bEnergy && bDamage);
    }
    const UOGAttributes* Attr=GetDefault<UOGAttributes>();
    TestEqual(TEXT("Starting health full"),Attr->GetHealth(),Attr->GetMaxHealth());
    TestEqual(TEXT("Starting energy full"),Attr->GetEnergy(),Attr->GetMaxEnergy());
    return true;
}
#endif
