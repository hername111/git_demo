#include <iostream>
#include <vector>
#include <string>
#include <iomanip> 
#include <algorithm>

using namespace std;

class Person {
protected:
    int id;
    string name;
    int level;
    double salary;
    static int count;

public:
    Person(const string& n, int l) : name(n), level(l), salary(0.0) {
        id = ++count;
    }

    virtual ~Person() {}

    virtual void pay() = 0;

    virtual double getSalary() const { return salary; }

    virtual void showInfo() const {
        cout << "员工编号: " << id << ", 姓名: " << name << ", 职位级别: " << level
             << ", 月工资（元）: " << fixed << setprecision(2) << salary << endl;
    }

    int getId() const { return id; }
    string getName() const { return name; }
    int getLevel() const { return level; }

    void setLevel(int l) { level = l; }

    static void setCount(int max_id) {
        if (max_id >= 2001) {
            count = max_id;
        } else {
            count = 2000;
        }
    }
};

int Person::count = 2000;

class Manager : virtual public Person {
private:
    const double FIXED_SALARY = 18000.0;

public:
    Manager(const string& n) : Person(n, 4) {}

    void pay() override {
        salary = FIXED_SALARY;
    }

    void showInfo() const override {
        cout << "经理\t\t员工编号: " << id << ", 姓名: " << name
             << ", 固定月薪（元）: " << fixed << setprecision(2) << FIXED_SALARY << endl;
    }
};

class Technician : public Person {
private:
    int work_hours;
    const double HOURLY_RATE = 100.0;

public:
    Technician(const string& n, int hours) : Person(n, 3), work_hours(hours) {}

    void pay() override {
        salary = work_hours * HOURLY_RATE;
    }

    void showInfo() const override {
        cout << "技术人员\t员工编号: " << id << ", 姓名: " << name
             << ", 月工作小时: " << work_hours
             << ", 月薪金额（元）: " << fixed << setprecision(2) << salary << endl;
    }

    void setWorkHours(int hours) { work_hours = hours; }
    int getWorkHours() const { return work_hours; }
};

class Salesman : virtual public Person {
protected:
    double sales_amount;
    const double COMMISSION_RATE = 0.04;

public:
    Salesman(const string& n, double sales) : Person(n, 1), sales_amount(sales) {}

    void pay() override {
        salary = sales_amount * COMMISSION_RATE;
    }

    void showInfo() const override {
        cout << "推销员\t\t员工编号: " << id << ", 姓名: " << name
             << ", 当月销售额（元）: " << fixed << setprecision(2) << sales_amount
             << ", 月薪金额（元）: " << fixed << setprecision(2) << salary << endl;
    }

    void setSalesAmount(double amount) { sales_amount = amount; }
    double getSalesAmount() const { return sales_amount; }
};

class SalesManager : public Person {
private:
    double department_sales;
    const double FIXED_SALARY_MANAGER = 5000.0;
    const double DEPT_COMMISSION_RATE = 0.02;

public:
    SalesManager(const string& n, double dept_sales)
        : Person(n, 2), department_sales(dept_sales) {}

    void pay() override {
        salary = FIXED_SALARY_MANAGER + (department_sales * DEPT_COMMISSION_RATE);
    }

    void showInfo() const override {
        cout << "销售经理\t员工编号: " << id << ", 姓名: " << name
             << ", 部门销售总额（元）: " << fixed << setprecision(2) << department_sales
             << ", 月薪金额（元）: " << fixed << setprecision(2) << salary << endl;
    }

    void setDepartmentSales(double amount) { department_sales = amount; }
    double getDepartmentSales() const { return department_sales; }
};

vector<Person*> employees;

void inputInfo() {
    cout << "\n录入员工资料会覆盖原先数据，请慎重！！！" << endl;
    char confirm;
    cout << "继续该操作吗 (Y/y): ";
    cin >> confirm;
    if (confirm != 'Y' && confirm != 'y') {
        cout << "操作取消。" << endl;
        return;
    }

    for (Person* p : employees) {
        delete p;
    }
    employees.clear();
    Person::setCount(2000);

    cout << "\n==== 输入公司员工花名册 ====" << endl;
    string name;
    int hours;
    double amount;

    cout << "\n输入经理姓名, 若输入 @ 表示结束" << endl;
    while (cout << "经理姓名: " && cin >> name && name != "@") {
        employees.push_back(new Manager(name));
    }

    cout << "\n输入技术人员姓名, 若输入 @ 表示结束" << endl;
    while (cout << "技术人员姓名: " && cin >> name && name != "@") {
        cout << "请输入 " << name << " 的月工作时间（小时）: ";
        if (!(cin >> hours)) { cin.clear(); cin.ignore(100, '\n'); cout << "输入无效，请重新输入。" << endl; continue; }
        employees.push_back(new Technician(name, hours));
    }

    cout << "\n输入销售经理姓名, 若输入 @ 表示结束" << endl;
    while (cout << "销售经理姓名: " && cin >> name && name != "@") {
        cout << "请输入 " << name << " 的部门当月销售总额（元）: ";
        if (!(cin >> amount)) { cin.clear(); cin.ignore(100, '\n'); cout << "输入无效，请重新输入。" << endl; continue; }
        employees.push_back(new SalesManager(name, amount));
    }

    cout << "\n输入推销员姓名, 若输入 @ 表示结束" << endl;
    while (cout << "推销员姓名: " && cin >> name && name != "@") {
        cout << "请输入 " << name << " 的当月销售额（元）: ";
        if (!(cin >> amount)) { cin.clear(); cin.ignore(100, '\n'); cout << "输入无效，请重新输入。" << endl; continue; }
        employees.push_back(new Salesman(name, amount));
    }

    cout << "\n录入完成。";
}

void addEmployee() {
    string name;
    int level;
    int hours;
    double amount;

    cout << "\n请输入员工姓名和职位级别 (4 经理, 3 技术人员, 2 销售经理, 1 推销员): ";
    if (!(cin >> name >> level)) {
        cin.clear(); cin.ignore(100, '\n');
        cout << "输入错误，增加员工失败。" << endl;
        return;
    }

    switch (level) {
        case 4: {
            employees.push_back(new Manager(name));
            cout << "经理 " << name << " 增加成功！" << " 员工编号为: " << employees.back()->getId() << endl;
            break;
        }
        case 3: {
            cout << "请输入 " << name << " 的月工作时间（小时）: ";
            if (!(cin >> hours)) { cin.clear(); cin.ignore(100, '\n'); cout << "输入无效，增加员工失败。" << endl; break; }
            employees.push_back(new Technician(name, hours));
            cout << "技术人员 " << name << " 增加成功！" << " 员工编号为: " << employees.back()->getId() << endl;
            break;
        }
        case 2: {
            cout << "请输入 " << name << " 的部门当月销售总额（元）: ";
            if (!(cin >> amount)) { cin.clear(); cin.ignore(100, '\n'); cout << "输入无效，增加员工失败。" << endl; break; }
            employees.push_back(new SalesManager(name, amount));
            cout << "销售经理 " << name << " 增加成功！" << " 员工编号为: " << employees.back()->getId() << endl;
            break;
        }
        case 1: { 
            cout << "请输入 " << name << " 的当月销售额（元）: ";
            if (!(cin >> amount)) { cin.clear(); cin.ignore(100, '\n'); cout << "输入无效，增加员工失败。" << endl; break; }
            employees.push_back(new Salesman(name, amount));
            cout << "推销员 " << name << " 增加成功！" << " 员工编号为: " << employees.back()->getId() << endl;
            break;
        }
        default: {
            cout << "职位级别输入错误，增加员工失败。" << endl;
            break;
        }
    }
}

void deleteEmployee() {
    int id_to_delete;
    cout << "请输入需删除的员工编号: ";
    if (!(cin >> id_to_delete)) {
        cin.clear(); cin.ignore(100, '\n');
        cout << "输入错误，删除失败。" << endl;
        return;
    }

    auto it = std::remove_if(employees.begin(), employees.end(),
        [&](Person* p) {
            if (p->getId() == id_to_delete) {
                cout << "编号为: " << id_to_delete << ", 姓名: " << p->getName() << " 的员工已经被删除！" << endl;
                delete p;
                return true;
            }
            return false;
        });

    if (it == employees.end()) {
        cout << "无此 " << id_to_delete << " 编号的员工！" << endl;
    }

    employees.erase(it, employees.end());
}

void monthPay() {
    double total_salary = 0.0;
    cout << "\n==== 月薪发放 ====" << endl;
    if (employees.empty()) {
        cout << "当前无员工数据，请先录入员工资料。" << endl;
        return;
    }
    for (Person* p : employees) {
        p->pay();
        p->showInfo();
        total_salary += p->getSalary();
    }
    cout << "\n本月公司总计发放薪水: " << fixed << setprecision(2) << total_salary << " 元" << endl;
}

void showSalary() {
    double total_salary = 0.0;

    cout << "\n==== 公司薪酬表 ====" << endl;
    if (employees.empty()) {
        cout << "当前无员工数据，请先录入员工资料。" << endl;
        return;
    }
    cout << setiosflags(ios::left)
         << setw(12) << "员工编号"
         << setw(15) << "姓名"
         << setw(15) << "职位级别"
         << setw(15) << "月工资（元）" << endl;
    cout << string(57, '-') << endl;

    for (Person* p : employees) {
        double current_salary = p->getSalary();

        cout << setiosflags(ios::left)
             << setw(12) << p->getId()
             << setw(15) << p->getName()
             << setw(15) << p->getLevel()
             << fixed << setprecision(2) << setw(15) << current_salary << endl;

        total_salary += current_salary;
    }
    cout << string(57, '-') << endl;
    cout << "合计" << fixed << setprecision(2) << "\t\t\t\t\t" << total_salary << " 元" << endl;
}

void showMenu() {
    cout << "\n****************************************" << endl;
    cout << " 公司薪酬管理系统" << endl;
    cout << "****************************************" << endl;
    cout << "0. 录入员工资料 (覆盖)" << endl;
    cout << "1. 增加员工" << endl;
    cout << "2. 删除员工" << endl;
    cout << "3. 月薪发放" << endl;
    cout << "4. 显示工资表" << endl;
    cout << "5. 退出系统" << endl;
    cout << "****************************************" << endl;
    cout << "请选择: ";
}

int main() {
    int choice;
    do {
        showMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }

        switch (choice) {
            case 0:
                inputInfo();
                break;
            case 1:
                addEmployee();
                break;
            case 2:
                deleteEmployee();
                break;
            case 3:
                monthPay();
                break;
            case 4:
                showSalary();
                break;
            case 5:
                cout << "感谢使用，系统退出。" << endl;
                break;
            default:
                cout << "无效选择，请重新输入！" << endl;
                break;
        }
        if (choice != 5) {
            cout << "\n按任意键继续 ......" << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }

    } while (choice != 5);

    for (Person* p : employees) {
        delete p;
    }
    employees.clear();

    return 0;
}
