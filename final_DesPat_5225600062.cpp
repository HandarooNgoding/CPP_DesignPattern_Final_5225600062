#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

// ==========================================
// 1. SINGLETON PATTERN: GameManager
// ==========================================
class GameManager {
private:
    int currentWave = 1;
    int score = 0;
    bool running = true;

    GameManager() {}

public:
    GameManager(const GameManager&) = delete;
    void operator=(const GameManager&) = delete;

    static GameManager& getInstance() {
        static GameManager instance;
        return instance;
    }

    void addScore(int points) { score += points; }
    int getScore() const { return score; }

    void nextWave() { currentWave++; }
    int getWave() const { return currentWave; }

    bool isRunning() const { return running; }
    void stopGame() { running = false; }
};

// ==========================================
// 2. FACTORY PATTERN: Monster & MonsterFactory
// ==========================================
enum class MonsterType {
    GOBLIN = 1,
    ORC = 2,
    DRAGON = 3
};

class Monster {
protected:
    std::string name;
    int hp;
    int rewardPoints;

public:
    Monster(std::string n, int h, int pts)
        : name(std::move(n)), hp(h), rewardPoints(pts) {}

    virtual ~Monster() = default;

    virtual void update() = 0;

    void takeDamage(int dmg) {
        hp -= dmg;
        if (hp < 0) hp = 0;
        std::cout << "  -> " << name << " terkena " << dmg
                  << " damage! Sisa HP: " << hp << "\n";
    }

    bool isAlive() const { return hp > 0; }
    std::string getName() const { return name; }
    int getHP() const { return hp; }
    int getRewardPoints() const { return rewardPoints; }
};

class Goblin : public Monster {
public:
    Goblin() : Monster("Goblin", 30, 10) {}

    void update() override {
        std::cout << "  [Goblin] Bergerak lincah mengintai arena (HP: " << hp << ")\n";
    }
};

class Orc : public Monster {
public:
    Orc() : Monster("Orc", 60, 25) {}

    void update() override {
        std::cout << "  [Orc] Melangkah berat sambil mengayunkan gada (HP: " << hp << ")\n";
    }
};

class Dragon : public Monster {
public:
    Dragon() : Monster("Dragon", 120, 60) {}

    void update() override {
        std::cout << "  [Dragon] Mengepakkan sayap & menyemburkan api (HP: " << hp << ")\n";
    }
};

class MonsterFactory {
public:
    static std::unique_ptr<Monster> createMonster(MonsterType type) {
        switch (type) {
            case MonsterType::GOBLIN:
                return std::make_unique<Goblin>();
            case MonsterType::ORC:
                return std::make_unique<Orc>();
            case MonsterType::DRAGON:
                return std::make_unique<Dragon>();
            default:
                return nullptr;
        }
    }
};

// ==========================================
// 3. GAME LOOP PATTERN: GameEngine
// ==========================================
class GameEngine {
private:
    std::vector<std::unique_ptr<Monster>> activeMonsters;
    int lastChoice = 0;
    int attackDamage = 20;

    void spawnMonster(MonsterType type) {
        auto monster = MonsterFactory::createMonster(type);
        if (monster) {
            std::cout << "  -> Spawn berhasil: " << monster->getName()
                      << " (HP: " << monster->getHP() << ")\n";
            activeMonsters.push_back(std::move(monster));
        }
    }

    void testSingletonProof() {
        GameManager& gm1 = GameManager::getInstance();
        GameManager& gm2 = GameManager::getInstance();

        gm1.addScore(15);
        std::cout << "\n--- Bukti Singleton ---\n";
        std::cout << "Alamat gm1 : " << &gm1 << "\n";
        std::cout << "Alamat gm2 : " << &gm2 << "\n";
        std::cout << "Skor via gm2: " << gm2.getScore() << "\n";
        std::cout << "Sama persis? " << (&gm1 == &gm2 ? "Ya (1 Instance)" : "Tidak") << "\n";
    }

    void processInput() {
        std::cout << "\n[GAME LOOP -> INPUT]\n";
        std::cout << "1. Spawn Goblin\n";
        std::cout << "2. Spawn Orc\n";
        std::cout << "3. Spawn Dragon\n";
        std::cout << "4. Serang Monster Terdepan (20 DMG)\n";
        std::cout << "5. Lanjut ke Wave Berikutnya\n";
        std::cout << "6. Uji Singleton (Cek Instance & Skor)\n";
        std::cout << "0. Keluar Game\n";
        std::cout << "Pilih aksi: ";

        if (!(std::cin >> lastChoice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            lastChoice = -1;
        }

        switch (lastChoice) {
            case 1:
                spawnMonster(MonsterType::GOBLIN);
                break;
            case 2:
                spawnMonster(MonsterType::ORC);
                break;
            case 3:
                spawnMonster(MonsterType::DRAGON);
                break;
            case 4:
                if (activeMonsters.empty()) {
                    std::cout << "  -> Tidak ada monster aktif di arena.\n";
                } else {
                    activeMonsters.front()->takeDamage(attackDamage);
                }
                break;
            case 5:
                GameManager::getInstance().nextWave();
                std::cout << "  -> Masuk ke Wave " << GameManager::getInstance().getWave() << "!\n";
                break;
            case 6:
                testSingletonProof();
                break;
            case 0:
                GameManager::getInstance().stopGame();
                std::cout << "  -> Menghentikan game...\n";
                break;
            default:
                std::cout << "  -> Pilihan tidak valid.\n";
                break;
        }
    }

    void update() {
        std::cout << "\n[GAME LOOP -> UPDATE]\n";
        GameManager& gm = GameManager::getInstance();
        if (!gm.isRunning()) {
            std::cout << "  -> Loop dihentikan.\n";
            return;
        }

        for (auto& m : activeMonsters) {
            if (m->isAlive()) {
                m->update();
            }
        }

        // Hapus monster yang sudah mati & tambahkan skor
        for (const auto& m : activeMonsters) {
            if (!m->isAlive()) {
                gm.addScore(m->getRewardPoints());
                std::cout << "  -> " << m->getName() << " dikalahkan! +"
                          << m->getRewardPoints() << " poin.\n";
            }
        }

        activeMonsters.erase(
            std::remove_if(activeMonsters.begin(), activeMonsters.end(),
                           [](const std::unique_ptr<Monster>& m) { return !m->isAlive(); }),
            activeMonsters.end()
        );
    }

    void render() {
        std::cout << "\n[GAME LOOP -> RENDER]\n";
        GameManager& gm = GameManager::getInstance();
        std::cout << "========================================\n";
        std::cout << " Wave: " << gm.getWave() << " | Skor: " << gm.getScore()
                  << " | Monster Aktif: " << activeMonsters.size() << "\n";
        std::cout << "========================================\n";

        if (activeMonsters.empty()) {
            std::cout << " Arena kosong.\n";
        } else {
            for (size_t i = 0; i < activeMonsters.size(); ++i) {
                std::cout << " " << (i + 1) << ". " << activeMonsters[i]->getName()
                          << " (HP: " << activeMonsters[i]->getHP() << ")\n";
            }
        }
    }

public:
    void run() {
        // Render kondisi awal sebelum input pertama
        std::cout << "=== MONSTER SPAWN MANAGER ===\n";
        render();

        while (GameManager::getInstance().isRunning()) {
            processInput();
            update();
            render();
        }

        std::cout << "\nGame selesai! Skor akhir kamu: "
                  << GameManager::getInstance().getScore() << "\n";
    }
};

int main() {
    GameEngine engine;
    engine.run();
    return 0;
}