// Ho va ten: Pham Chi Nguyen
// MSSV: 25120397
// Phan 3 - Sau khi Refactor: Nhan vat game (Composition)

#include <iostream>
#include <memory>
#include <string>

// Chieu 1: Hanh vi di chuyen
class MovementBehavior {
public:
    virtual ~MovementBehavior() = default;
    virtual void move() const = 0;
};

class WalkMovement : public MovementBehavior {
public:
    void move() const override {
        std::cout << "  - Di chuyen: Di bo tren mat dat\n";
    }
};

class FlyMovement : public MovementBehavior {
public:
    void move() const override {
        std::cout << "  - Di chuyen: Bay tren khong\n";
    }
};

// muon them kieu "Boi" (SwimMovement), chi can viet them DUNG 1 lop nay,
// khong phai sua GameCharacter hay cac lop vu khi.

// Chieu 2: Hanh vi tan cong / Vu khi
class WeaponBehavior {
public:
    virtual ~WeaponBehavior() = default;
    virtual void attack() const = 0;
};

class SwordWeapon : public WeaponBehavior {
public:
    void attack() const override {
        std::cout << "  - Tan cong: Chem bang Kiem (sat thuong 25)\n";
    }
};

class BowWeapon : public WeaponBehavior {
public:
    void attack() const override {
        std::cout << "  - Tan cong: Ban Cung tam xa (sat thuong 20)\n";
    }
};

class MagicWeapon : public WeaponBehavior {
public:
    void attack() const override {
        std::cout << "  - Tan cong: Tung Phep thuat (sat thuong 35)\n";
    }
};

//Lop GameCharacter su dung Hop thanh (HAS-A)
class GameCharacter {
private:
    std::string name;
    int HP;
    std::unique_ptr<MovementBehavior> movement;
    std::unique_ptr<WeaponBehavior> weapon;

public:
    GameCharacter(const std::string& charName,
                  int initialHp,
                  std::unique_ptr<MovementBehavior> initMove,
                  std::unique_ptr<WeaponBehavior> initWeapon)
        : name(charName),
          HP(initialHp),
          movement(std::move(initMove)),
          weapon(std::move(initWeapon)) {}

    void takeDamage(int dmg) {
        HP -= dmg;
        if (HP < 0) HP = 0;
    }

    int getHp() const { return HP; }
    std::string getName() const { return name; }

    // Doi kieu di chuyen ngay luc chay ma khong tao doi tuong nhan vat moi
    void setMovement(std::unique_ptr<MovementBehavior> newMove) {
        movement = std::move(newMove);
    }

    // Doi vu khi ngay luc chay ma khong tao doi tuong nhan vat moi
    void setWeapon(std::unique_ptr<WeaponBehavior> newWeapon) {
        weapon = std::move(newWeapon);
    }

    // Giao viec cho 2 thanh phan ben trong
    void move() const {
        if (movement) movement->move();
    }

    void attack() const {
        if (weapon) weapon->attack();
    }

    void showStatus() const {
        std::cout << "[" << name << " | HP: " << HP << " | Dia chi: " << this << "]\n";
        move();
        attack();
    }
};

int main() {
    std::cout << "=====================================================\n";
    std::cout << "Ho va ten: Pham Chi Nguyen\n";
    std::cout << "MSSV: 25120397\n";
    std::cout << "Phan 3 - Sau Refactor: Nhan vat game (Hop thanh)\n";
    std::cout << "=====================================================\n\n";

    // Bang chung 1: so luong lop hanh vi tang theo phep CONG thay vi NHAN
    int moveTypes = 2; // Walk, Fly
    int weaponTypes = 3;  // Sword, Bow, Magic

    std::cout << "----- BANG CHUNG 1: KHONG CON BUNG NO LOP CON -----\n";
    std::cout << "Hien tai (2 di chuyen + 3 vu khi): " << (moveTypes + weaponTypes) << " lop hanh vi (+ 1 GameCharacter)\n";
    std::cout << "Neu them 1 kieu di chuyen (Swim): " << (moveTypes + 1 + weaponTypes) << " lop hanh vi (chi +1 lop moi)\n";
    std::cout << "Neu them 2 kieu phong thu (Shield/Dodge): " << (moveTypes + 1 + weaponTypes + 2) << " lop hanh vi (so voi 18 lop con o Ke thua)\n\n";

    // Bang chung 2: Chay lai DUNG ca kiem thu luc chay cua ban Ke thua
    std::cout << "----- BANG CHUNG 2: KIEM THU DOI HANH VI LUC CHAY -----\n";
    GameCharacter hero(
        "Hero-01",
        100,
        std::make_unique<WalkMovement>(),
        std::make_unique<SwordWeapon>()
    );
    const GameCharacter* initAddress = &hero;

    hero.takeDamage(20);
    std::cout << "1. Trang thai ban dau (sau khi mat 20 HP):\n";
    hero.showStatus();

    // Nhan vat nhat Cung va bua Bay => doi truc tiep tren cung doi tuong hero
    std::cout << "\n2. Nhan vat nhat Cung + bua Bay -> doi thanh phan ben trong `hero`:\n";
    hero.setMovement(std::make_unique<FlyMovement>());
    hero.setWeapon(std::make_unique<BowWeapon>());
    hero.showStatus();

    bool sameObject = (&hero == initAddress);
    bool hpPreserved = (hero.getHp() == 80);

    std::cout << "\n----- KET QUA KIEM THU -----\n";
    std::cout << "  - Giu nguyen cung 1 doi tuong: " << (sameObject ? "YES" : "NO") << "\n";
    std::cout << "  - Giu nguyen HP = 80: " << (hpPreserved ? "YES" : "NO") << "\n\n";

    return 0;
}
