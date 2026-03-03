#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <algorithm>

enum class CharacterType { KNIGHT, ARCHER, MAGE, TANK, SUPPORT, SPECIAL, NONE };

struct CharacterSlot {
    CharacterType type;
    sf::RectangleShape shape;
    sf::Text label;
    bool isSelected = false;
};

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Party Selection System");
    sf::Font font;
    font.loadFromFile("arial.ttf"); // อย่าลืมเตรียมไฟล์ font นะครับ

    std::vector<std::string> names = {"KNIGHT", "ARCHER", "MAGE", "TANK", "SUPPORT", "SPECIAL"};
    std::vector<CharacterSlot> buttons;
    std::vector<CharacterType> selectedParty;

    // สร้างปุ่มเลือกตัวละคร 6 ปุ่ม
    for (int i = 0; i < 6; ++i) {
        CharacterSlot slot;
        slot.type = static_cast<CharacterType>(i);
        slot.shape.setSize(sf::Vector2f(150, 50));
        slot.shape.setPosition(50, 50 + (i * 70));
        slot.shape.setFillColor(sf::Color::Blue);
        
        slot.label.setFont(font);
        slot.label.setString(names[i]);
        slot.label.setCharacterSize(20);
        slot.label.setPosition(60, 60 + (i * 70));
        
        buttons.push_back(slot);
    }

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);

                for (auto& btn : buttons) {
                    if (btn.shape.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                        
                        // ตรวจสอบว่าตัวละครนี้ถูกเลือกอยู่ใน Party หรือยัง
                        auto it = std::find(selectedParty.begin(), selectedParty.end(), btn.type);

                        if (it != selectedParty.end()) {
                            // 1. ถ้ากดตัวเดิม -> ยกเลิกการเลือก (Remove)
                            selectedParty.erase(it);
                            btn.isSelected = false;
                            btn.shape.setFillColor(sf::Color::Blue);
                        } 
                        else if (selectedParty.size() < 3) {
                            // 2. ถ้ายังไม่เลือกและทีมยังไม่เต็ม -> เพิ่มเข้าทีม (Add)
                            selectedParty.push_back(btn.type);
                            btn.isSelected = true;
                            btn.shape.setFillColor(sf::Color::Green);
                        }
                    }
                }
            }
        }

        window.clear();
        
        // วาดปุ่มเลือก
        for (auto& btn : buttons) {
            window.draw(btn.shape);
            window.draw(btn.label);
        }

        // แสดงรายชื่อ Party ปัจจุบัน
        sf::Text status;
        status.setFont(font);
        status.setCharacterSize(25);
        status.setPosition(400, 50);
        std::string partyStr = "Current Party (" + std::to_string(selectedParty.size()) + "/3):\n";
        for (auto p : selectedParty) {
            partyStr += "- " + names[static_cast<int>(p)] + "\n";
        }
        status.setString(partyStr);
        window.draw(status);

        window.display();
    }
    return 0;
}