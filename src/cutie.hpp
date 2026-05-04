#pragma once
#include <string>
using namespace std;

// ─────────────────────────────────────────────
//  Abstract Base Class: Cutie
// ─────────────────────────────────────────────
class Cutie {
private:
    string description;
    int cuteness_rating;

public:
    Cutie(string description, int cuteness_rating) {
        this->description = description;
        this->cuteness_rating = cuteness_rating;
    }

    virtual string get_description() = 0;
    virtual int get_cuteness_rating() = 0;

    virtual ~Cutie() = default;
};

// ─────────────────────────────────────────────
//  Concrete Cutie: Puppy
// ─────────────────────────────────────────────
class Puppy : public Cutie {
public:
    Puppy() : Cutie("A fluffy little puppy", 10) {}

    string get_description() override {
        return "Puppy: A fluffy little puppy";
    }

    int get_cuteness_rating() override { return 10; }
};

// ─────────────────────────────────────────────
//  Concrete Cutie: Kitty
// ─────────────────────────────────────────────
class Kitty : public Cutie {
public:
    Kitty() : Cutie("A tiny kitten with big eyes", 9) {}

    string get_description() override {
        return "Kitty: A tiny kitten with big eyes";
    }

    int get_cuteness_rating() override { return 9; }
};

// ─────────────────────────────────────────────
//  Concrete Cutie: PygmyMarmoset
// ─────────────────────────────────────────────
class PygmyMarmoset : public Cutie {
public:
    PygmyMarmoset() : Cutie("World's smallest monkey", 11) {}

    string get_description() override {
        return "PygmyMarmoset: World's smallest monkey";
    }

    int get_cuteness_rating() override { return 11; }
};