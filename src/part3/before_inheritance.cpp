// Ho va ten: Pham Chi Nguyen
// MSSV: 25120397
// Phan 3 - Truoc khi Refactor: Nhan vat game (thiet ke Ke thua co van de)

#include <iostream>
#include <string>

class GameCharacter {
protected:
    std::string name;
    int HP;

public:
    GameCharacter(const std::string& name, int initHP = 100) : name(name), HP(initHP) {}
    virtual ~GameCharacter() = default;

    void takeDamage(int dmg) {
        HP -= dmg;
        if (HP < 0) { HP = 0; }
    }

    int getHp() const { return HP; }
    std::string getName() const { return name; }

    virtual void move() const = 0;
    virtual void attack() const = 0;

    void showStatus() const {
        std::cout << "[" << name << " | HP: " << HP << " | Dia chi: " << this << "]\n";
        move();
        attack();
    }
};

// problem 1: bung no lop con
// 2 kieu di chuyen (Walk, Fly) x 3 vu khi (Sword, Bow, Magic) = 6 lop con

// nhom: Di bo (Walk)
class WalkSwordCharacter : public GameCharacter {
public:
    using GameCharacter::GameCharacter;
    //dung de ke thua lai constructor cua lop cha => khong go lai constructor o cac lop con
    void move() const override   { std::cout << "  - Di chuyen: Di bo tren mat dat\n"; }
    void attack() const override { std::cout << "  - Tan cong: Chem bang Kiem (sat thuong 25)\n"; }
};

class WalkBowCharacter : public GameCharacter {
public:
    using GameCharacter::GameCharacter;
    // repeat y het logic "Di bo" cua WalkSwordCharacter
    void move() const override   { std::cout << "  - Di chuyen: Di bo tren mat dat\n"; }
    void attack() const override { std::cout << "  - Tan cong: Ban Cung tam xa (sat thuong 20)\n"; }
};

class WalkMagicCharacter : public GameCharacter {
public:
    using GameCharacter::GameCharacter;
    // repeat logic "Di bo" lan 3
    void move() const override   { std::cout << "  - Di chuyen: Di bo tren mat dat\n"; }
    void attack() const override { std::cout << "  - Tan cong: Tung Phep thuat (sat thuong 35)\n"; }
};

//nhom: Bay (Fly)
class FlySwordCharacter : public GameCharacter {
public:
    using GameCharacter::GameCharacter;
    void move() const override   { std::cout << "  - Di chuyen: Bay tren khong\n"; }
    // repeat y het logic "Chem bang Kiem" cua WalkSwordCharacter
    void attack() const override { std::cout << "  - Tan cong: Chem bang Kiem (sat thuong 25)\n"; }
};

class FlyBowCharacter : public GameCharacter {
public:
    using GameCharacter::GameCharacter;
    //repeat logic "Bay" lan 2 va logic "Ban Cung" lan 2
    void move() const override   { std::cout << "  - Di chuyen: Bay tren khong\n"; }
    void attack() const override { std::cout << "  - Tan cong: Ban Cung tam xa (sat thuong 20)\n"; }
};

class FlyMagicCharacter : public GameCharacter {
public:
    using GameCharacter::GameCharacter;
    //repeat logic "Bay" lan 3 va logic "Phep thuat" lan 2
    void move() const override   { std::cout << "  - Di chuyen: Bay tren khong\n"; }
    void attack() const override { std::cout << "  - Tan cong: Tung Phep thuat (sat thuong 35)\n"; }
};

int main() {
    std::cout << "=====================================================\n";
    std::cout << "Ho va ten: Pham Chi Nguyen\n";
    std::cout << "MSSV: 25120397\n";
    std::cout << "Phan 3 - Truoc Refactor: Nhan vat game (Ke thua)\n";
    std::cout << "=====================================================\n\n";

    // Bang chung 1: Dem so luong lop con
    int moveTypes = 2; // Walk, Fly
    int weaponTypes = 3;  // Sword, Bow, Magic
    std::cout << "----- BANG CHUNG 1: BUNG NO LOP CON -----\n";
    std::cout << "Hien tai (" << moveTypes << " di chuyen x " << weaponTypes << " vu khi): "
              << (moveTypes * weaponTypes) << " lop con\n";
    std::cout << "Neu them 1 kieu di chuyen (Swim): "
              << ((moveTypes + 1) * weaponTypes) << " lop con (+3 lop moi)\n";
    std::cout << "Neu them 2 kieu phong thu (Shield/Dodge): "
              << ((moveTypes + 1) * weaponTypes * 2) << " lop con\n\n";

    // Bang chung 2: Khong doi duoc vu khi/di chuyen luc chay
    std::cout << "----- BANG CHUNG 2: KIEM THU DOI HANH VI LUC CHAY -----\n";
    WalkSwordCharacter hero("Hero-01", 100);
    hero.takeDamage(20); // HP con 80
    std::cout << "1. Trang thai ban dau (sau khi mat 20 HP):\n";
    hero.showStatus();

    // Kich ban: Hero-01 nhat duoc Cung va bua Bay -> muon doi sang Fly + Bow
    // Voi Ke thua, khong co cach nao bien doi tuong hero thanh FlyBowCharacter.
    // Neu tao doi tuong moi ma khong sao chep thu cong toan bo trang thai, du lieu bi lech:
    std::cout << "\n2. Nhan vat nhat Cung + bua Bay -> phai tao doi tuong FlyBowCharacter moi:\n";
    FlyBowCharacter heroNew("Hero-01");
    heroNew.showStatus();

    bool sameObject = (static_cast<const GameCharacter*>(&hero) == static_cast<const GameCharacter*>(&heroNew));
    bool hpPreserved = (heroNew.getHp() == 80);

    std::cout << "\n----- KET QUA KIEM THU -----\n";
    std::cout << "  - Giu nguyen cung 1 doi tuong: " << (sameObject ? "YES" : "NO") << "\n";
    std::cout << "  - Giu nguyen HP = 80: " << (hpPreserved ? "YES" : "NO") << "\n\n";

    return 0;
}
