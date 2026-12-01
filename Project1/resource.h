#pragma once
#include <string>
#include "fine_config.h"

enum class ResourceType { BOOK, MAGAZINE, ELECTRONIC };

class Resource {
protected:
    int id;
    std::string name;
    int total;
    int available;
    int loanDays;
    ResourceType type;

public:
    Resource(int i, std::string n, int t, int days, ResourceType ty)
        : id(i), name(n), total(t), available(t), loanDays(days), type(ty) {
    }

    virtual ~Resource() {}

    int getId() const { return id; }
    std::string getName() const { return name; }
    int getTotal() const { return total; }
    int getAvailable() const { return available; }
    int getLoanDays() const { return loanDays; }
    ResourceType getType() const { return type; }

    virtual void decAvailable() { if (available > 0) --available; }
    virtual void incAvailable() { if (available < total) ++available; }

    virtual double fineRate() const = 0;
    virtual bool isElectronic() const { return false; }
    virtual void show() const = 0;
};

class Book : public Resource {
    std::string author;
    std::string isbn;
public:
    Book(int i, std::string n, std::string a, std::string is, int t)
        : Resource(i, n, t, 30, ResourceType::BOOK), author(a), isbn(is) {
    }
    double fineRate() const override { return FineConfig::BOOK_FINE; }
    void show() const override;
};

class Magazine : public Resource {
    std::string issue;
public:
    Magazine(int i, std::string n, std::string is, int t)
        : Resource(i, n, t, 14, ResourceType::MAGAZINE), issue(is) {
    }
    double fineRate() const override { return FineConfig::MAG_FINE; }
    void show() const override;
};

class Electronic : public Resource {
    std::string format;
public:
    Electronic(int i, std::string n, std::string f)
        : Resource(i, n, 999999, 7, ResourceType::ELECTRONIC), format(f) {
    }
    double fineRate() const override { return FineConfig::ELEC_FINE; }
    bool isElectronic() const override { return true; }
    void decAvailable() override {}
    void incAvailable() override {}
    void show() const override;
};