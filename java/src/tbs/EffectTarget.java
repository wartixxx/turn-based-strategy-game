package tbs;

public interface EffectTarget
{
    void takeSpellDamage(int damage);
    void healFromSpell(int amount);
    void addEffect(EffectType type, int turns, int power);
    void clearEffects();
    boolean hasEffect(EffectType type);
}