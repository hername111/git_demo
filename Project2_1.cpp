#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <memory>

using namespace std;

class Person;
class SalesManager;

class Command {
public:
    virtual ~Command() {}
    virtual void execute() = 0;
    virtual string getName() const = 0;
};

class InputInfoCommand : public Command {
public:
    void execute() override;
    string getName() const override { return "录入员工资料 (覆盖)"; }
};

class AddEmployeeCommand : public Command {
public:
    void execute() override;
    string getName() const override { return "增加员工"; }
};

class DeleteEmployeeCommand : public Command {
public:
    void execute() override;
    string getName() const override { return "删除员工"; }
};

class MonthPayCommand : public Command {
public:
    void execute() override;
    string getName() const override { return "月薪发放"; }
};

class ShowSalaryCommand : public Command {
public:
    void execute() override;
    string getName() const override { return "显示工资表"; }
};

class ExitCommand : public Command {
public:
    void execute() override;
    string getName() const override { return "退出系统"; }
};

class DataManager {
private:
    static const string DATA_FILE;
    
public:
    static void saveToFile(const vector<Person*>& employees);
    static void loadFromFile(vector<Person*>& employees);
    static int findMaxId(const vector<Person*>& employees);
};

const string DataManager::DATA_FILE = "employees.csv";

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

    virtual string toCSV() const = 0;
    virtual void fromCSV(const vector<string>& fields) = 0;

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

    static vector<string> split(const string& s, char delimiter) {
        vector<string> tokens;
        string token;
        istringstream tokenStream(s);
        while (getline(tokenStream, token, delimiter)) {
            tokens.push_back(token);
        }
        return tokens;
    }
};

int Person::count = 2000;

class Manager : public Person {
private:
    const double FIXED_SALARY = 18000.0;

public:
    Manager(const string& n) : Person(n, 4) {}
    Manager() : Person("", 4) {}

    void pay() override {
        salary = FIXED_SALARY;
    }

    void showInfo() const override {
        cout << "经理\t\t员工编号: " << id << ", 姓名: " << name
             << ", 固定月薪（元）: " << fixed << setprecision(2) << FIXED_SALARY << endl;
    }

    string toCSV() const override {
        return "4," + to_string(id) + "," + name + ",0,0,0";
    }

    void fromCSV(const vector<string>& fields) override {
        id = stoi(fields[1]);
        name = fields[2];
    }
};

class Technician : public Person {
private:
    int work_hours;
    const double HOURLY_RATE = 100.0;

public:
    Technician(const string& n, int hours) : Person(n, 3), work_hours(hours) {}
    Technician() : Person("", 3), work_hours(0) {}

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

    string toCSV() const override {
        return "3," + to_string(id) + "," + name + "," + to_string(work_hours) + ",0,0";
    }

    void fromCSV(const vector<string>& fields) override {
        id = stoi(fields[1]);
        name = fields[2];
        work_hours = stoi(fields[3]);
    }
};

class Salesman : public Person {
private:
    double sales_amount;
    const double COMMISSION_RATE = 0.04;
    int manager_id;

public:
    Salesman(const string& n, double sales, int mgr_id = 0) 
        : Person(n, 1), sales_amount(sales), manager_id(mgr_id) {}
    Salesman() : Person("", 1), sales_amount(0), manager_id(0) {}

    void pay() override {
        salary = sales_amount * COMMISSION_RATE;
    }

    void showInfo() const override {
        cout << "推销员\t\t员工编号: " << id << ", 姓名: " << name
             << ", 当月销售额（元）: " << fixed << setprecision(2) << sales_amount
             << ", 所属经理ID: " << (manager_id > 0 ? to_string(manager_id) : "无")
             << ", 月薪金额（元）: " << fixed << setprecision(2) << salary << endl;
    }

    void setSalesAmount(double amount) { sales_amount = amount; }
    double getSalesAmount() const { return sales_amount; }
    void setManagerId(int mgr_id) { manager_id = mgr_id; }
    int getManagerId() const { return manager_id; }

    string toCSV() const override {
        return "1," + to_string(id) + "," + name + ",0," + to_string(sales_amount) + "," + to_string(manager_id);
    }

    void fromCSV(const vector<string>& fields) override {
        id = stoi(fields[1]);
        name = fields[2];
        sales_amount = stod(fields[4]);
        manager_id = stoi(fields[5]);
    }
};

class SalesManager : public Person {
private:
    double department_sales; // 部门基础销售额，销售员的销售额在此基础上叠加 
    double total_sales; // 部门总销售额 
    const double FIXED_SALARY_MANAGER = 5000.0;
    const double DEPT_COMMISSION_RATE = 0.02;
    vector<int> subordinate_ids;

public:
    SalesManager(const string& n, double dept_sales)
        : Person(n, 2), department_sales(dept_sales) {}
    SalesManager() : Person("", 2), department_sales(0) {}

    void pay() override {
    	total_sales = department_sales;
        for (auto emp : getSubordinates()) {
            total_sales += emp->getSalesAmount();
        }
        salary = FIXED_SALARY_MANAGER + (total_sales * DEPT_COMMISSION_RATE);
    }

    void showInfo() const override {
        cout << "销售经理\t员工编号: " << id << ", 姓名: " << name
             << ", 部门销售总额（元）: " << fixed << setprecision(2) << total_sales
             << ", 下属推销员数量: " << subordinate_ids.size()
             << ", 月薪金额（元）: " << fixed << setprecision(2) << salary << endl;
    }

    void setDepartmentSales(double amount) { department_sales = amount; }
    double getDepartmentSales() const { return department_sales; }
    
    void addSubordinate(int salesman_id) {
        subordinate_ids.push_back(salesman_id);
    }
    
    void removeSubordinate(int salesman_id) {
        subordinate_ids.erase(
            remove_if(subordinate_ids.begin(), subordinate_ids.end(),
                [=](int id) { return id == salesman_id; }),
            subordinate_ids.end()
        );
    }
    
    vector<Salesman*> getSubordinates() const {
        vector<Salesman*> subordinates;
        for (auto emp : getAllEmployees()) {
            if (Salesman* salesman = dynamic_cast<Salesman*>(emp)) {
                if (salesman->getManagerId() == this->id) {
                    subordinates.push_back(salesman);
                }
            }
        }
        return subordinates;
    }

    const vector<int>& getSubordinateIds() const { return subordinate_ids; }

    string toCSV() const override {
        string subordinates_str;
        for (size_t i = 0; i < subordinate_ids.size(); i++) {
            if (i > 0) subordinates_str += ";";
            subordinates_str += to_string(subordinate_ids[i]);
        }
        return "2," + to_string(id) + "," + name + ",0," + to_string(department_sales) + "," + subordinates_str;
    }

    void fromCSV(const vector<string>& fields) override {
        id = stoi(fields[1]);
        name = fields[2];
        department_sales = stod(fields[4]);
        
        if (fields.size() > 5 && !fields[5].empty()) {
            vector<string> id_list = split(fields[5], ';');
            for (const auto& id_str : id_list) {
                if (!id_str.empty()) {
                    subordinate_ids.push_back(stoi(id_str));
                }
            }
        }
    }
    
private:
    static vector<Person*> getAllEmployees();
};

vector<Person*> employees;
vector<unique_ptr<Command>> commands;

void DataManager::saveToFile(const vector<Person*>& employees) {
    ofstream file(DATA_FILE);
    if (!file.is_open()) {
        cerr << "无法打开文件进行保存: " << DATA_FILE << endl;
        return;
    }
    
    file << "type,id,name,hours,sales,manager_id,subordinates" << endl;
    
    for (const auto& emp : employees) {
        file << emp->toCSV() << endl;
    }
    
    file.close();
    cout << "数据已保存到: " << DATA_FILE << endl;
}

void DataManager::loadFromFile(vector<Person*>& employees) {
    ifstream file(DATA_FILE);
    if (!file.is_open()) {
        cout << "未找到数据文件，将创建新文件。" << endl;
        return;
    }
    
    string line;
    getline(file, line);
    
    int max_id = 2000;
    
    while (getline(file, line)) {
        vector<string> fields = Person::split(line, ',');
        if (fields.size() < 6) continue;
        
        int type = stoi(fields[0]);
        Person* person = nullptr;
        
        switch (type) {
            case 4:
                person = new Manager();
                break;
            case 3:
                person = new Technician();
                break;
            case 2:
                person = new SalesManager();
                break;
            case 1:
                person = new Salesman();
                break;
            default:
                continue;
        }
        
        person->fromCSV(fields);
        employees.push_back(person);
        
        if (person->getId() > max_id) {
            max_id = person->getId();
        }
    }
    
    Person::setCount(max_id);
    file.close();
    cout << "数据已从文件加载: " << DATA_FILE << endl;
}

int DataManager::findMaxId(const vector<Person*>& employees) {
    int max_id = 2000;
    for (const auto& emp : employees) {
        if (emp->getId() > max_id) {
            max_id = emp->getId();
        }
    }
    return max_id;
}

vector<Person*> SalesManager::getAllEmployees() {
    return employees;
}

SalesManager* findSalesManagerById(int id) {
    for (auto emp : employees) {
        if (SalesManager* sm = dynamic_cast<SalesManager*>(emp)) {
            if (sm->getId() == id) {
                return sm;
            }
        }
    }
    return nullptr;
}

vector<SalesManager*> getAllSalesManagers() {
    vector<SalesManager*> managers;
    for (auto emp : employees) {
        if (SalesManager* sm = dynamic_cast<SalesManager*>(emp)) {
            managers.push_back(sm);
        }
    }
    return managers;
}

void InputInfoCommand::execute() {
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
    int mgr_id;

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
        cout << "请输入 " << name << " 的部门基础销售额（元）: ";
        if (!(cin >> amount)) { cin.clear(); cin.ignore(100, '\n'); cout << "输入无效，请重新输入。" << endl; continue; }
        employees.push_back(new SalesManager(name, amount));
    }

    cout << "\n输入推销员姓名, 若输入 @ 表示结束" << endl;
    while (cout << "推销员姓名: " && cin >> name && name != "@") {
        cout << "请输入 " << name << " 的当月销售额（元）: ";
        if (!(cin >> amount)) { cin.clear(); cin.ignore(100, '\n'); cout << "输入无效，请重新输入。" << endl; continue; }
        
        vector<SalesManager*> sales_managers = getAllSalesManagers();
        if (!sales_managers.empty()) {
            cout << "请选择所属销售经理 (输入经理编号): " << endl;
            for (auto sm : sales_managers) {
                cout << "  " << sm->getId() << " - " << sm->getName() << endl;
            }
            cout << "销售经理编号: ";
            if (!(cin >> mgr_id)) { 
                cin.clear(); cin.ignore(100, '\n'); 
                cout << "输入无效，将不分配销售经理。" << endl;
                mgr_id = 0;
            }
            
            bool valid_mgr = false;
            for (auto sm : sales_managers) {
                if (sm->getId() == mgr_id) {
                    valid_mgr = true;
                    break;
                }
            }
            if (!valid_mgr) {
                cout << "无效的经理编号，将不分配销售经理。" << endl;
                mgr_id = 0;
            }
        } else {
            mgr_id = 0;
        }
        
        Salesman* salesman = new Salesman(name, amount, mgr_id);
        employees.push_back(salesman);
        
        if (mgr_id > 0) {
            SalesManager* manager = findSalesManagerById(mgr_id);
            if (manager) {
                manager->addSubordinate(salesman->getId());
            }
        }
    }

    DataManager::saveToFile(employees);
    cout << "\n录入完成并已保存。" << endl;
}

void AddEmployeeCommand::execute() {
    string name;
    int level;
    int hours;
    double amount;
    int mgr_id;

    cout << "\n请输入员工姓名和职位级别 (4 经理, 3 技术人员, 2 销售经理, 1 推销员): ";
    if (!(cin >> name >> level)) {
        cin.clear(); cin.ignore(100, '\n');
        cout << "输入错误，增加员工失败。" << endl;
        return;
    }

    Person* new_employee = nullptr;
    
    switch (level) {
        case 4: {
            new_employee = new Manager(name);
            cout << "经理 " << name << " 增加成功！" << " 员工编号为: " << new_employee->getId() << endl;
            break;
        }
        case 3: {
            cout << "请输入 " << name << " 的月工作时间（小时）: ";
            if (!(cin >> hours)) { cin.clear(); cin.ignore(100, '\n'); cout << "输入无效，增加员工失败。" << endl; return; }
            new_employee = new Technician(name, hours);
            cout << "技术人员 " << name << " 增加成功！" << " 员工编号为: " << new_employee->getId() << endl;
            break;
        }
        case 2: {
            cout << "请输入 " << name << " 的部门基础销售额（元）: ";
            if (!(cin >> amount)) { cin.clear(); cin.ignore(100, '\n'); cout << "输入无效，增加员工失败。" << endl; return; }
            new_employee = new SalesManager(name, amount);
            cout << "销售经理 " << name << " 增加成功！" << " 员工编号为: " << new_employee->getId() << endl;
            break;
        }
        case 1: { 
            cout << "请输入 " << name << " 的当月销售额（元）: ";
            if (!(cin >> amount)) { cin.clear(); cin.ignore(100, '\n'); cout << "输入无效，增加员工失败。" << endl; return; }
            
            vector<SalesManager*> sales_managers = getAllSalesManagers();
            
            if (!sales_managers.empty()) {
                cout << "请选择所属销售经理 (输入经理编号): " << endl;
                for (auto sm : sales_managers) {
                    cout << "  " << sm->getId() << " - " << sm->getName() << endl;
                }
                cout << "销售经理编号 (输入0表示无经理): ";
                if (!(cin >> mgr_id)) { 
                    cin.clear(); cin.ignore(100, '\n'); 
                    mgr_id = 0;
                }
                
                if (mgr_id != 0) {
                    bool valid_mgr = false;
                    for (auto sm : sales_managers) {
                        if (sm->getId() == mgr_id) {
                            valid_mgr = true;
                            break;
                        }
                    }
                    if (!valid_mgr) {
                        cout << "无效的经理编号，将不分配销售经理。" << endl;
                        mgr_id = 0;
                    }
                }
            } else {
                mgr_id = 0;
            }
            
            new_employee = new Salesman(name, amount, mgr_id);
            cout << "推销员 " << name << " 增加成功！" << " 员工编号为: " << new_employee->getId() << endl;
            
            if (mgr_id > 0) {
                SalesManager* manager = findSalesManagerById(mgr_id);
                if (manager) {
                    manager->addSubordinate(new_employee->getId());
                }
            }
            break;
        }
        default: {
            cout << "职位级别输入错误，增加员工失败。" << endl;
            return;
        }
    }
    
    if (new_employee) {
        employees.push_back(new_employee);
        DataManager::saveToFile(employees);
    }
}

void DeleteEmployeeCommand::execute() {
    int id_to_delete;
    cout << "请输入需删除的员工编号: ";
    if (!(cin >> id_to_delete)) {
        cin.clear(); cin.ignore(100, '\n');
        cout << "输入错误，删除失败。" << endl;
        return;
    }

    auto it = remove_if(employees.begin(), employees.end(),
        [&](Person* p) {
            if (p->getId() == id_to_delete) {
                cout << "编号为: " << id_to_delete << ", 姓名: " << p->getName() << " 的员工已经被删除！" << endl;
                
                if (SalesManager* sm = dynamic_cast<SalesManager*>(p)) {
                    for (auto salesman : sm->getSubordinates()) {
                        salesman->setManagerId(0);
                    }
                }
                else if (Salesman* salesman = dynamic_cast<Salesman*>(p)) {
                    int mgr_id = salesman->getManagerId();
                    if (mgr_id > 0) {
                        SalesManager* manager = findSalesManagerById(mgr_id);
                        if (manager) {
                            manager->removeSubordinate(id_to_delete);
                        }
                    }
                }
                
                delete p;
                return true;
            }
            return false;
        });

    if (it == employees.end()) {
        cout << "无此 " << id_to_delete << " 编号的员工！" << endl;
        return;
    }

    employees.erase(it, employees.end());
    DataManager::saveToFile(employees);
}

void MonthPayCommand::execute() {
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

void ShowSalaryCommand::execute() {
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

void ExitCommand::execute() {
    cout << "感谢使用，系统退出。" << endl;
    DataManager::saveToFile(employees);
}

void initializeCommands() {
    commands.push_back(make_unique<InputInfoCommand>());
    commands.push_back(make_unique<AddEmployeeCommand>());
    commands.push_back(make_unique<DeleteEmployeeCommand>());
    commands.push_back(make_unique<MonthPayCommand>());
    commands.push_back(make_unique<ShowSalaryCommand>());
    commands.push_back(make_unique<ExitCommand>());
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
    initializeCommands();
    
    DataManager::loadFromFile(employees);
    
    int choice;
    do {
        showMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }

        if (choice >= 0 && static_cast<size_t>(choice) < commands.size()) {
            commands[choice]->execute();
            
            if (static_cast<size_t>(choice) != commands.size() - 1) {
                cout << "\n按任意键继续 ......" << endl;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin.get();
            }
        } else if (static_cast<size_t>(choice) != commands.size() - 1) {
            cout << "无效选择，请重新输入！" << endl;
        }
    } while (static_cast<size_t>(choice) != commands.size() - 1);

    for (Person* p : employees) {
        delete p;
    }
    employees.clear();

    return 0;
}
