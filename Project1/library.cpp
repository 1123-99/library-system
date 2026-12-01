#include "library.h"
#include "date_util.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>
#include <stdexcept>
#include <ctime>

Library::~Library() {
    for (auto r : resources) delete r;
    for (auto u : users) delete u;
}

// ========== 查找 ==========
Resource* Library::findRes(int id) {
    for (auto r : resources) {
        if (r && r->getId() == id) return r;
    }
        
    return nullptr;
}

const Resource* Library::findRes(int id) const {
    for (auto r : resources) {
        if (r && r->getId() == id) return r;
    }
    return nullptr;
}

User* Library::findUser(const std::string& id) {
    for (auto u : users) if (u->getId() == id) return u;
    return nullptr;
}

const User* Library::findUser(const std::string& id) const {
    for (auto u : users) if (u->getId() == id) return u;
    return nullptr;
}

BorrowRecord* Library::findActive(const std::string& uid, int rid) {
    for (auto& r : records)
        if (r.getUserId() == uid && r.getResourceId() == rid && !r.isReturned())
            return &r;
    return nullptr;
}

double Library::rateOf(int rid) const {
    for (auto r : resources) if (r->getId() == rid) return r->fineRate();
    return 0.0;
}

void Library::autoExpireElec() {
    for (auto& r : records)
        if (!r.isReturned() && r.getResType() == ResourceType::ELECTRONIC
            && r.getDueTime() <= currentTime)
            r.autoExpire();
}

void Library::syncFine(const std::string& uid)
{
    User* u = findUser(uid);
    if (!u) return;

    
}
bool Library::hasOverdueRecord(const std::string& uid)
{
    time_t now = time(nullptr);
    for (auto& rec : records)
    {
        if (rec.getUserId() != uid) continue;
        if (rec.isReturned()) continue;
        if (rec.overdueDays(now) > 0)
        {
            return true;
        }
    }
    return false;
}



void Library::advanceDays(int days) {
    if (days < 0) throw std::runtime_error("推进天数不能为负");
    currentTime += static_cast<time_t>(days) * 24 * 3600;
    autoExpireElec();
    
}

User* Library::login(const std::string& id, const std::string& pwd) {
    autoExpireElec();
    User* u = findUser(id);
    if (!u || u->getPassword() != pwd) return nullptr;
    
    return u;
}

// ========== 初始化（防重复）==========
void Library::initDemo() {
    if (demoLoaded) {
        return;
    }
    resources.push_back(new Book(1, "C++ Primer", "Stanley Lippman", "978-0133976892", 3));
    resources.push_back(new Magazine(2, "计算机学报", "2026-01", 2));
    resources.push_back(new Electronic(3, "在线算法课程", "PDF"));
    users.push_back(new Student("S001000001", "张三", "123456", "计科1班"));
    users.push_back(new Teacher("T20260001", "李老师", "123456", "计算机系"));

    demoLoaded = true;
}

void Library::addUser(User* u) {
    // 查重：判断该用户ID是否已经存在
    for (auto item : users)
    {
        if (item->getId() == u->getId())
        {
            std::cout << "错误：用户编号【" << u->getId() << "】已经存在，添加失败！" << std::endl;
            return;
        }
    }
    users.push_back(u);
}


// ========== ISBN-13 校验（格式 + 校验位）==========
bool Library::isValidISBN(const std::string& isbn) {
    std::string d;
    for (char c : isbn) {
        if (c == '-' || c == ' ') continue;
        if (!std::isdigit((unsigned char)c)) return false;
        d += c;
    }
    if (d.size() != 13) return false;
    if (d.substr(0, 3) != "978" && d.substr(0, 3) != "979") return false;
    int sum = 0;
    for (int i = 0; i < 12; ++i) {
        int v = d[i] - '0';
        sum += (i % 2 == 0) ? v : v * 3;
    }
    int check = (10 - (sum % 10)) % 10;
    return check == (d[12] - '0');
}

// ========== 添加图书 ==========
bool Library::addBook(int id, const std::string& name, const std::string& author,
    const std::string& isbn, int total) {
    if (findRes(id)) throw std::runtime_error("资源ID已存在");
    if (name.empty()) throw std::runtime_error("书名不能为空");
    if (!isValidISBN(isbn)) throw std::runtime_error("ISBN格式或校验位错误(须合法ISBN-13)");
    if (total <= 0) throw std::runtime_error("馆藏数量须大于0");
    resources.push_back(new Book(id, name, author, isbn, total));
    saveResources();
    std::cout << "  [成功] 已添加图书《" << name << "》" << std::endl;
    return true;
}

// ========== 添加杂志 ==========
bool Library::addMagazine(int id, const std::string& name, const std::string& issue, int total) {
    if (findRes(id)) throw std::runtime_error("资源ID已存在");
    if (name.empty()) throw std::runtime_error("杂志名不能为空");
    if (issue.empty()) throw std::runtime_error("期号不能为空");
    if (total <= 0) throw std::runtime_error("馆藏数量须大于0");
    resources.push_back(new Magazine(id, name, issue, total));
    saveResources();
    std::cout << "  [成功] 已添加杂志《" << name << "》" << std::endl;
    return true;
}

// ========== 添加电子资源 ==========
bool Library::addElectronic(int id, const std::string& name, const std::string& format) {
    if (findRes(id)) throw std::runtime_error("资源ID已存在");
    if (name.empty()) throw std::runtime_error("资源名不能为空");
    if (format.empty()) throw std::runtime_error("格式不能为空(如PDF/MP4)");
    resources.push_back(new Electronic(id, name, format));
    saveResources();
    std::cout << "  [成功] 已添加电子资源《" << name << "》" << std::endl;
    return true;
}

// ========== 展示 ==========
void Library::showResources() const {
    std::cout << "===== 资源列表 =====" << std::endl;
    if (resources.empty()) { std::cout << "  (暂无资源)" << std::endl; return; }
    for (auto r : resources) r->show();
}

void Library::showUsers() const {
    std::cout << "===== 用户列表 =====" << std::endl;
    for (auto u : users) u->show();
}

void Library::showReservations() const { reservations.show(); }

void Library::showOverdue() {
    autoExpireElec();
    std::cout << "===== 逾期清单 =====" << std::endl;
    bool any = false;
    for (auto& r : records) {
        if (r.isReturned()) continue;
        int d = r.overdueDays(currentTime);
        if (d > 0) {
            any = true;
            std::cout << "  用户#" << r.getUserId() << " 资源#" << r.getResourceId()
                << " 逾期" << d << "天" << std::endl;
        }
    }
    if (!any) std::cout << "  无逾期" << std::endl;
}

// ========== 业务 ==========
void Library::borrow(const std::string& uid, int rid) {
    autoExpireElec();
    User* u = findUser(uid);
    Resource* r = findRes(rid);
    if (!u || !r) throw std::runtime_error("用户或资源不存在");
    bool overdue = hasOverdueRecord(uid);
    if (u->isFrozen() || overdue)
        throw std::runtime_error("账号已冻结：存在逾期图书或未缴罚金，请处理后再操作");
    if (u->getBorrowedCount() >= u->getMaxBorrow()) throw std::runtime_error("借阅数量超限");
    if (findActive(uid, rid)) throw std::runtime_error("已借阅该资源");
    if (!r->isElectronic() && r->getAvailable() <= 0) throw std::runtime_error("无库存，请预约");

    if (!r->isElectronic()) r->decAvailable();
    time_t due = currentTime + static_cast<time_t>(r->getLoanDays()) * 86400;
    records.push_back(BorrowRecord(uid, rid, r->getType(), currentTime, due));
    u->incBorrowed();
    std::cout << "  [成功] 借阅《" << r->getName() << "》应还:"
        << DateUtil::format(due) << std::endl;
}

void Library::returnBook(const std::string& uid, int rid) {
    autoExpireElec();
    User* u = findUser(uid);
    Resource* r = findRes(rid);
    BorrowRecord* br = findActive(uid, rid);
    if (!u || !r || !br) throw std::runtime_error("未找到未归还记录");

    int od = br->overdueDays(currentTime);
    double fineVal = od * r->fineRate() * u->fineFactor();
    if (fineVal > 20.0) fineVal = 20.0;
    br->markReturn(currentTime, fineVal);

    if (!r->isElectronic()) r->incAvailable();
    u->decBorrowed();

    std::cout << "  [成功] 归还《" << r->getName() << "》";
    if (od > 0) {
        std::cout << " 逾期" << od << "天，罚金:" << br->getFine() << "元";
        u->addFine(br->getFine());
        std::cout << "，账号已冻结";
    }
    std::cout << std::endl;

    std::string next;
    if (reservations.popNext(rid, next))
        std::cout << "  [通知] 预约者 " << next << " 可借阅" << std::endl;
}

void Library::renew(const std::string& uid, int rid) {
    autoExpireElec();
    User* u = findUser(uid);
    Resource* r = findRes(rid);
    BorrowRecord* br = findActive(uid, rid);
    if (!u || !r || !br) throw std::runtime_error("未找到未归还记录");
    bool overdue = hasOverdueRecord(uid);
    if (u->isFrozen() || overdue)
        throw std::runtime_error("账号已冻结：存在逾期图书或未缴罚金，请处理后再操作");

    if (r->isElectronic()) throw std::runtime_error("电子资源无需续借");
    if (br->getRenewCount() >= 2) throw std::runtime_error("续借次数超限");
    if (br->overdueDays(currentTime) > 0) throw std::runtime_error("逾期不可续借");
    if (hasReserve(rid)) {
        throw std::runtime_error("该资源已有预约，无法续借");
    }
    br->renew(static_cast<long long>(r->getLoanDays()) * 86400);
    std::cout << "  [成功] 续借，新应还:" << DateUtil::format(br->getDueTime()) << std::endl;
    
}

void Library::reserve(const std::string& uid, int rid) {
    autoExpireElec();
    User* u = findUser(uid);
    Resource* r = findRes(rid);
    if (!u || !r) throw std::runtime_error("用户或资源不存在");
    bool overdue = hasOverdueRecord(uid);
    if (u->isFrozen() || overdue)
        throw std::runtime_error("账号已冻结：存在逾期图书或未缴罚金，请处理后再操作");

    if (r->isElectronic()) throw std::runtime_error("电子资源不限量，无需预约");
    if (r->getAvailable() > 0) throw std::runtime_error("还有库存，请直接借");
    reservations.add(uid, rid, u->isTeacher());
    std::cout << "  [成功] 已加入预约队列" << std::endl;
}

bool Library::hasReserve(int rid) const
{
    return reservations.hasResource(rid);
}






double Library::getUserFine(const std::string& uid) const
{
    const double rate = 0.5;      // 0.5元每天
    const double maxSingle = 20.0;// 单本上限20元
    double total = 0.0;

    for (const auto& br : records)
    {
        if (br.getUserId() == uid && !br.isReturned())
        {
            int overdue = br.overdueDays(currentTime);
            double f = overdue * rate;
            if (f > maxSingle)
                f = maxSingle;
            total += f;
        }
    }
    return total;
}


void Library::payFine(const std::string& uid) {
    User* u = findUser(uid);
    if (!u) return;
    if (u->getUnpaidFine() <= 0) { std::cout << "  无欠费（注：在借图书逾期罚金需归还图书时结算）" << std::endl; return; }
    std::cout << "  应缴:" << u->getUnpaidFine() << "元，确认缴纳?(1确认/0取消): ";
    int c; std::cin >> c;
    if (c == 1) { u->payFine(); std::cout << "  [成功] 罚金已缴清，账号已解冻" << std::endl; }
    else std::cout << "  已取消" << std::endl;
}

// ========== 持久化 ==========
void Library::saveUsers() const {
    std::ofstream ofs("users.txt");
    for (auto u : users)
        ofs << u->getId() << " " << u->getName() << " " << u->getPassword() << " "
        << u->getDept() << " " << u->getBorrowedCount() << " "
        << u->getMaxBorrow() << " " << u->isFrozen() << " "
        << u->getUnpaidFine() << " " << u->isTeacher() << std::endl;
    ofs.close();
}

void Library::loadUsers() {
    std::ifstream ifs("users.txt");
    if (!ifs) return;
    std::string id, name, pwd, dept;
    int bc, mb, fr, isT;
    double uf;
    while (ifs >> id >> name >> pwd >> dept >> bc >> mb >> fr >> uf >> isT) {
        if (isT) addUser(new Teacher(id, name, pwd, dept));
        else addUser(new Student(id, name, pwd, dept));
    }
    ifs.close();
}

void Library::saveResources() const {
    std::ofstream ofs("resources.txt");
    for (auto r : resources)
        ofs << static_cast<int>(r->getType()) << " " << r->getId() << " "
        << r->getName() << " " << r->getTotal() << " " << r->getAvailable()
        << " " << r->getLoanDays() << std::endl;
    ofs.close();
}

void Library::loadResources() {
    std::ifstream ifs("resources.txt");
    if (!ifs) return;
    int type, id, total, avail, days;
    std::string name;
    while (ifs >> type >> id >> name >> total >> avail >> days) {
        if (type == 0) resources.push_back(new Book(id, name, "未知", "未知", total));
        else if (type == 1) resources.push_back(new Magazine(id, name, "未知", total));
        else resources.push_back(new Electronic(id, name, "未知"));
    }
    ifs.close();
}

void Library::saveRecords() const {
    std::ofstream ofs("records.txt");
    for (const auto& r : records)
        ofs << r.getUserId() << " " << r.getResourceId() << " "
        << static_cast<int>(r.getResType()) << " " << r.isReturned()
        << " " << r.getFine() << " " << r.getRenewCount() << std::endl;
    ofs.close();
}

void Library::loadRecords() {
    
}

void Library::showMyBorrow(const std::string& uid)
{
    User* u = findUser(uid);
    if (!u)
        throw std::runtime_error("用户不存在");

    std::cout << "\n===== 我的借阅列表 =====\n";
    bool hasRecord = false;
    for (auto& br : this->records)
    {
        if (br.getUserId() == uid && !br.isReturned())
        {
            hasRecord = true;
            int rid = br.getResourceId();
            Resource* r = findRes(rid);
            int od = br.overdueDays(currentTime);

            std::cout << "资源ID：" << rid
                << " 书名：" << r->getName()
                << " 应还时间：" << DateUtil::format(br.getDueTime());
            if (od > 0)
            {
                std::cout << " 【已逾期" << od << "天】";
            }
            std::cout << std::endl;
        }
    }
    if (!hasRecord)
    {
        std::cout << "暂无在借图书\n";
    }
    std::cout << "========================\n";
}


