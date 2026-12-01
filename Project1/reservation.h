#pragma once
#include <string>
#include <vector>

struct ResItem {
    std::string userId;
    int resourceId;
    bool teacher;
};

class ReservationQueue {
    std::vector<ResItem> q;
public:
    void add(std::string u, int r, bool t) { q.push_back({ u, r, t }); }
    bool popNext(int rid, std::string& out);

    void show() const;
    bool hasResource(int rid) const;

    int size() const { return static_cast<int>(q.size()); }
};