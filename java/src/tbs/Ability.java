package tbs;

public interface Ability
{
    String getName();
    int getManaCost();
    double getRange();
    boolean targetsAllies();
    void apply(EffectTarget target);
    Ability copy();
}