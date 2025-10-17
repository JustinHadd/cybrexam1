#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

class Secret {
private:
    std::string data;
    bool read = false;
public:
    explicit Secret(std::string d) : data(std::move(d)) {}

    // TODO: implement readOnce()
    // Should:
    // 1. Return the secret data only on the first call
    // 2. Throw an exception (e.g., std::runtime_error)
    //    if someone tries to read it again
};

class Cat {
public:
    std::string name;
    std::string color;
    Cat(std::string n, std::string c) : name(std::move(n)), color(std::move(c)) {}
};

class Owner {
private:
    std::string name;
    Secret password;
    std::vector<Cat> cats;
    bool authenticated = false;
public:
    Owner(std::string n, Secret p) : name(std::move(n)), password(std::move(p)) {}

    bool authenticate(const std::string& input) {
        try {
            std::string pw = password.readOnce(); // uses your implementation
            authenticated = (pw == input);
            return authenticated;
        } catch (const std::exception& e) {
            std::cerr << "Authentication failed: " << e.what() << "\n";
            return false;
        }
    }

    void addCat(const Cat& cat) {
        if (!authenticated) {
            std::cerr << "Access denied: not authenticated.\n";
            return;
        }
        cats.push_back(cat);
    }

    void showCats() const {
        std::cout << name << "'s Cats:\n";
        for (const auto& c : cats)
            std::cout << " - " << c.name << " (" << c.color << ")\n";
    }
};

int main() {
    Owner alice("Alice", Secret("cat123"));
    if (alice.authenticate("cat123")) {
        alice.addCat(Cat("Whiskers", "white"));
        alice.addCat(Cat("Mittens", "gray"));
    }
    alice.showCats();

    // Second attempt should fail after you implement readOnce()
    alice.authenticate("cat123");
}
