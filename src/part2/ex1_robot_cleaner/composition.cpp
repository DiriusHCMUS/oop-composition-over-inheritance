// Ho va ten: Pham Chi Nguyen
// MSSV: 25120397
// Phan 2 - Vi du 1: Robot hut bui (Hop thanh)

#include <iostream>
#include <memory>
#include <string>

// chieu bien doi 1: Che do di chuyen (interface)
class MoveMode {
public:
    // destructor ao bat buoc co khi xoa doi tuong lop con qua con tro lop cha
    virtual ~MoveMode() = default;
    virtual void move() const = 0;
};

class StraightMove : public MoveMode {
public:
    void move() const override {
        std::cout << "- Move: Di thang theo hang song song\n";
    }
};

class ZigzagMove : public MoveMode {
public:
    void move() const override {
        std::cout << "- Move: Di zic-zac quet toan bo san\n";
    }
};

class WallFollowMove : public MoveMode {
public:
    void move() const override {
        std::cout << "- Move: Di bam sat mep tuong\n";
    }
};

// chieu bien doi 2: Che do lam sach (interface)
class CleanMode {
public:
    virtual ~CleanMode() = default;
    virtual void clean() const = 0;
};

class VacuumClean : public CleanMode {
public:
    void clean() const override {
        std::cout << "- Clean: Hut bui kho\n";
    }
};

class MopClean : public CleanMode {
public:
    void clean() const override {
        std::cout << "- Clean: Lau san uot\n";
    }
};

class VacuumAndMopClean : public CleanMode {
public:
    void clean() const override {
        std::cout << "- Clean: Vua hut bui vua lau san uot\n";
    }
};

// lop Robot duy nhat su dung HAS-A
// Robot CO MOT MoveMode va CO MOT CleanMode => khong can tao 9 lop con
class RobotCleaner {
private:
    std::string name;

    std::unique_ptr<MoveMode> moveMode;
    std::unique_ptr<CleanMode> cleanMode;

public:
    RobotCleaner(const std::string& robotName,
                 std::unique_ptr<MoveMode> initialMove,
                 std::unique_ptr<CleanMode> initialClean)
        : name(robotName),
          moveMode(std::move(initialMove)),
          cleanMode(std::move(initialClean)) {}

    // cho phep doi che do di chuyen ngay trong luc chuong trinh dang chay
    void setMoveMode(std::unique_ptr<MoveMode> newMove) {
        moveMode = std::move(newMove);
    }

    void setCleanMode(std::unique_ptr<CleanMode> newClean) {
        cleanMode = std::move(newClean);
    }

    // delegation cho 2 bo phan ben trong
    void run() const {
        std::cout << "[" << name << "] Bat dau hoat dong:\n";
        if (moveMode) {
            moveMode->move();
        }
        if (cleanMode) {
            cleanMode->clean();
        }
    }
};

int main() {
    std::cout << "===========================================\n";
    std::cout << "Ho va ten: Pham Chi Nguyen\n";
    std::cout << "MSSV: 25120397\n";
    std::cout << "Phan 2 - Vi du 1: Robot hut bui (Hop thanh)\n";
    std::cout << "===========================================\n\n";

    // chi khoi tao only one object robot voi 2 che do ban dau
    RobotCleaner robot(
        "Robo-01",
        std::make_unique<ZigzagMove>(),
        std::make_unique<VacuumAndMopClean>()
    );
    robot.run();

    // khi het nuoc: doi CleanMode ngay luc chay, giu nguyen doi tuong `robot`
    std::cout << "\n[Event] Het nuoc lau san! Doi sang che do chi hut bui:\n";
    robot.setCleanMode(std::make_unique<VacuumClean>());
    robot.run();

    // khi don xong giua phong: doi MoveMode sang bam mep tuong ngay luc chay
    std::cout << "\n[Event] Don xong giua phong! Doi sang bam sat mep tuong:\n";
    robot.setMoveMode(std::make_unique<WallFollowMove>());
    robot.run();

    return 0;
}
