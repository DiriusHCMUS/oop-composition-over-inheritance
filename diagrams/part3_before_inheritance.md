# Sơ đồ lớp – Phần 3 (Trước khi Refactor): Nhân vật game bằng Kế thừa

```mermaid
classDiagram
    class GameCharacter {
        <<abstract>>
        #string name
        #int hp
        +takeDamage(dmg) void
        +move()* void
        +attack()* void
        +showStatus() void
    }

    class WalkSwordCharacter {
        +move() void
        +attack() void
    }
    class WalkBowCharacter {
        +move() void
        +attack() void
    }
    class WalkMagicCharacter {
        +move() void
        +attack() void
    }
    class FlySwordCharacter {
        +move() void
        +attack() void
    }
    class FlyBowCharacter {
        +move() void
        +attack() void
    }
    class FlyMagicCharacter {
        +move() void
        +attack() void
    }

    GameCharacter <|-- WalkSwordCharacter
    GameCharacter <|-- WalkBowCharacter
    GameCharacter <|-- WalkMagicCharacter
    GameCharacter <|-- FlySwordCharacter
    GameCharacter <|-- FlyBowCharacter
    GameCharacter <|-- FlyMagicCharacter
```
