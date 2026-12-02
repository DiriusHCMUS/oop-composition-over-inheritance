// Ho va ten: Pham Chi Nguyen
// MSSV: 25120397
// Phan 2 - Vi du 1: Robot hut bui (Ke thua)

#include <iostream>
#include <string>

// Lop cha truu tuong mo ta Robot don nha chung
class RobotCleaner {
protected:
    std::string name;

public:
    explicit RobotCleaner(const std::string& robotName) : name(robotName) {}

    // destructor ao de sure giai phong dung khi dung da hinh
    virtual ~RobotCleaner() = default;

    // moi lop con phai tu cai dat
    virtual void move() const = 0;
    virtual void clean() const = 0;

    void run() const {
        std::cout << "[" << name << "] Bat dau hoat dong:\n";
        move();
        clean();
    }
};

//cac lop con ket hop 2 chieu: move x clean
//voi 3 kieu move x 3 kieu clean => can 3 x 3 = 9 lop con
//4 lop dai dien de minh hoa han che

class StraightVacuumRobot : public RobotCleaner {
public:
    explicit StraightVacuumRobot(const std::string& n) : RobotCleaner(n) {}

    void move() const override {
        std::cout << "- Move: Di thang theo hang song song\n";
    }
    void clean() const override {
        std::cout << "- Clean: Hut bui kho\n";
    }
};

class ZigzagVacuumRobot : public RobotCleaner {
public:
    explicit ZigzagVacuumRobot(const std::string& n) : RobotCleaner(n) {}

    void move() const override {
        std::cout << "- Move: Di zic-zac quet toan bo san\n";
    }
    void clean() const override {
        //lap lai y het logic "Hut bui kho" cua StraightVacuumRobot
        std::cout << "- Clean: Hut bui kho\n";
    }
};

class ZigzagVacuumAndMopRobot : public RobotCleaner {
public:
    explicit ZigzagVacuumAndMopRobot(const std::string& n) : RobotCleaner(n) {}

    void move() const override {
        //lap lai y het logic "Di zic-zac" cua ZigzagVacuumRobot
        std::cout << "- Move: Di zic-zac quet toan bo san\n";
    }
    void clean() const override {
        std::cout << "- Clean: Vua hut bui vua lau san uot\n";
    }
};

class WallFollowVacuumRobot : public RobotCleaner {
public:
    explicit WallFollowVacuumRobot(const std::string& n) : RobotCleaner(n) {}

    void move() const override {
        std::cout << "- Move: Di bam sat mep tuong\n";
    }
    void clean() const override {
        //lap lai logic "Hut bui kho"
        std::cout << "- Clean: Hut bui kho\n";
    }
};

int main() {
    std::cout << "=========================================\n";
    std::cout << "Ho va ten: Pham Chi Nguyen\n";
    std::cout << "MSSV: 25120397\n";
    std::cout << "Phan 2 - Vi du 1: Robot hut bui (Ke thua)\n";
    std::cout << "=========================================\n\n";

    // KB1: robot bat dau voi che do Zigzag + Vua hut vua lau
    ZigzagVacuumAndMopRobot robot("Robo-01");
    robot.run();

    // han che: khi binh nuoc het, khong the doi `robot` sang che do "chi hut bui"
    // vi kieu du lieu cua `robot` da bi chot cung luc bien dich.
    // muon doi che do, bat buoc phai tao mot doi tuong robot KHAC:

    std::cout << "\n[Event] Het nuoc lau san! Khong doi duoc che do tren cung doi tuong.\n";
    std::cout << "=> Phai tao doi tuong moi (ZigzagVacuumRobot):\n";
    ZigzagVacuumRobot robotAfterDry("Robo-01 (new 1)");
    robotAfterDry.run();

    std::cout << "\n[Event] Chuyen sang don mep tuong!\n";
    std::cout << "=> Phai tao doi tuong moi (WallFollowVacuumRobot):\n";
    WallFollowVacuumRobot robotWall("Robo-01 (new 2)");
    robotWall.run();

    return 0;
}
