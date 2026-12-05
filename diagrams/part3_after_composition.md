# Sơ đồ lớp – Phần 3 (Sau khi Refactor): Nhân vật game bằng Hợp thành

```mermaid
classDiagram
    class GameCharacter {
        -string name
        -int hp
        -unique_ptr~MovementBehavior~ movement
        -unique_ptr~WeaponBehavior~ weapon
        +takeDamage(dmg) void
        +setMovement(newMove) void
        +setWeapon(newWeapon) void
        +move() void
        +attack() void
        +showStatus() void
    }

    class MovementBehavior {
        <<interface>>
        +move()* void
    }

    class WeaponBehavior {
        <<interface>>
        +attack()* void
    }

    GameCharacter *-- MovementBehavior : has-a
    GameCharacter *-- WeaponBehavior : has-a

    MovementBehavior <|.. WalkMovement
    MovementBehavior <|.. FlyMovement

    WeaponBehavior <|.. SwordWeapon
    WeaponBehavior <|.. BowWeapon
    WeaponBehavior <|.. MagicWeapon
```
