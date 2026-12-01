#include "reservation.h"
#include <iostream>

void ReservationQueue::show() const {
    std::cout << "===== 预约队列 =====" << std::endl;
    if (q.empty()) { std::cout << "  无预约" << std::endl; return; }
    for (const auto& x : q)
        std::cout << "  用户#" << x.userId << " 资源#" << x.resourceId
        << (x.teacher ? " [教师优先]" : "") << std::endl;
}

bool ReservationQueue::popNext(int rid, std::string& out)
{
    // 第一轮优先找老师
    for (auto it = q.begin(); it != q.end(); ++it)
    {
        if (it->resourceId == rid && it->teacher == true)
        {
            out = it->userId;
            q.erase(it);
            return true;
        }
    }
    // 第二轮找普通用户
    for (auto it = q.begin(); it != q.end(); ++it)
    {
        if (it->resourceId == rid)
        {
            out = it->userId;
            q.erase(it);
            return true;
        }
    }
    return false;
}

bool ReservationQueue::hasResource(int rid) const
{
    for (const auto& item : q)
    {
        if (item.resourceId == rid)
        {
            return true;
        }
    }
    return false;
}
