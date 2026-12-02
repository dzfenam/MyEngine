#pragma once

class IDamageable {
public:
    virtual ~IDamageable() = default;

    // Funções puramente virtuais = obrigas quem herdar a implementá-las
    virtual void TakeDamage(int damage) = 0;
    virtual void Die() = 0;
};