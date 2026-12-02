# Sơ đồ lớp – Phần 2, VD 1: Robot hút bụi

## 1. (Inheritance) – Bùng nổ 3 × 3 = 9 lớp con

```mermaid
classDiagram
    class RobotCleaner {
        #string name
        +move()* void
        +clean()* void
        +run() void
    }

    RobotCleaner <|-- StraightVacuumRobot
    RobotCleaner <|-- StraightMopRobot
    RobotCleaner <|-- StraightVacuumAndMopRobot
    RobotCleaner <|-- ZigzagVacuumRobot
    RobotCleaner <|-- ZigzagMopRobot
    RobotCleaner <|-- ZigzagVacuumAndMopRobot
    RobotCleaner <|-- WallFollowVacuumRobot
    RobotCleaner <|-- WallFollowMopRobot
    RobotCleaner <|-- WallFollowVacuumAndMopRobot
```

## 2. (Composition) – 1 lớp Robot + 2 thành phần độc lập

```mermaid
classDiagram
    class RobotCleaner {
        -string name
        -unique_ptr~MoveMode~ moveMode
        -unique_ptr~CleanMode~ cleanMode
        +setMoveMode(newMove) void
        +setCleanMode(newClean) void
        +run() void
    }

    class MoveMode {
        <<interface>>
        +move()* void
    }

    class CleanMode {
        <<interface>>
        +clean()* void
    }

    RobotCleaner *-- MoveMode : has-a
    RobotCleaner *-- CleanMode : has-a

    MoveMode <|.. StraightMove
    MoveMode <|.. ZigzagMove
    MoveMode <|.. WallFollowMove

    CleanMode <|.. VacuumClean
    CleanMode <|.. MopClean
    CleanMode <|.. VacuumAndMopClean
```
