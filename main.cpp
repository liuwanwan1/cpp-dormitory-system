#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <map>

using namespace std;

class Student {
private:
    string studentId;
    string name;
    string college;

public:
    Student() {}

    Student(const string& id, const string& n, const string& c)
        : studentId(id), name(n), college(c) {}

    string getStudentId() const { return studentId; }
    string getName() const { return name; }
    string getCollege() const { return college; }

    void setStudentId(const string& id) { studentId = id; }
    void setName(const string& n) { name = n; }
    void setCollege(const string& c) { college = c; }

    friend ostream& operator<<(ostream& out, const Student& s) {
        out << s.studentId << "," << s.name << "," << s.college;
        return out;
    }

    friend istream& operator>>(istream& in, Student& s) {
        string line;
        if (!getline(in, line)) return in;
        stringstream ss(line);
        getline(ss, s.studentId, ',');
        getline(ss, s.name, ',');
        getline(ss, s.college, ',');
        return in;
    }

    void display() const {
        cout << left << setw(12) << studentId
             << setw(12) << name
             << setw(16) << college;
    }

    void displayDetail() const {
        cout << "学号: " << studentId << endl;
        cout << "姓名: " << name << endl;
        cout << "学院: " << college << endl;
    }
};

class Dormitory {
private:
    string building;
    string room;
    int bedCount;
    vector<Student> residents;
    double waterFee;
    double electricityFee;

public:
    Dormitory() : bedCount(0), waterFee(0.0), electricityFee(0.0) {}

    Dormitory(const string& b, const string& r, int bc)
        : building(b), room(r), bedCount(bc), waterFee(0.0), electricityFee(0.0) {}

    string getBuilding() const { return building; }
    string getRoom() const { return room; }
    int getBedCount() const { return bedCount; }
    int getResidentCount() const { return residents.size(); }
    double getWaterFee() const { return waterFee; }
    double getElectricityFee() const { return electricityFee; }
    const vector<Student>& getResidents() const { return residents; }
    vector<Student>& getResidents() { return residents; }

    void setBuilding(const string& b) { building = b; }
    void setRoom(const string& r) { room = r; }
    void setBedCount(int bc) { bedCount = bc; }

    bool hasVacancy() const {
        return residents.size() < bedCount;
    }

    int getVacancyCount() const {
        return bedCount - residents.size();
    }

    bool addResident(const Student& s) {
        if (!hasVacancy()) return false;
        residents.push_back(s);
        return true;
    }

    bool removeResident(const string& studentId) {
        auto it = find_if(residents.begin(), residents.end(),
            [&studentId](const Student& s) { return s.getStudentId() == studentId; });
        if (it != residents.end()) {
            residents.erase(it);
            return true;
        }
        return false;
    }

    bool hasResident(const string& studentId) const {
        return any_of(residents.begin(), residents.end(),
            [&studentId](const Student& s) { return s.getStudentId() == studentId; });
    }

    void setUtilityFees(double water, double electricity) {
        waterFee = water;
        electricityFee = electricity;
    }

    double perCapitaFee() const {
        if (residents.empty()) return 0.0;
        return (waterFee + electricityFee) / residents.size();
    }

    void display() const {
        cout << left << setw(10) << building
             << setw(10) << room
             << setw(8) << bedCount
             << setw(10) << residents.size()
             << setw(10) << (hasVacancy() ? "有空位" : "已满")
             << setw(12) << fixed << setprecision(2) << waterFee
             << setw(12) << electricityFee
             << setw(12) << perCapitaFee() << endl;

        if (!residents.empty()) {
            cout << "  入住学生:" << endl;
            for (const auto& s : residents) {
                cout << "    ";
                s.display();
                cout << endl;
            }
        }
    }

    string toCSV() const {
        stringstream ss;
        ss << building << "," << room << "," << bedCount << ","
           << waterFee << "," << electricityFee;
        for (const auto& s : residents) {
            ss << ";" << s;
        }
        return ss.str();
    }

    void fromCSV(const string& line) {
        size_t pos = line.find(',');
        size_t start = 0;
        vector<string> tokens;
        while (pos != string::npos) {
            tokens.push_back(line.substr(start, pos - start));
            start = pos + 1;
            pos = line.find(',', start);
        }
        tokens.push_back(line.substr(start));

        if (tokens.size() < 5) return;
        building = tokens[0];
        room = tokens[1];
        bedCount = stoi(tokens[2]);
        waterFee = stod(tokens[3]);
        electricityFee = stod(tokens[4]);
        residents.clear();

        if (tokens.size() > 5) {
            string studentsStr = tokens[5];
            stringstream stuStream(studentsStr);
            string studentLine;
            while (getline(stuStream, studentLine, ';')) {
                if (studentLine.empty()) continue;
                stringstream stuSS(studentLine);
                Student s;
                stuSS >> s;
                residents.push_back(s);
            }
        }
    }
};

class DormitorySystem {
private:
    vector<Dormitory> dormitories;
    string filename;

    bool isValidStudentId(const string& id) const {
        return !id.empty() && id.length() <= 20;
    }

    bool confirmAction(const string& message) const {
        char c;
        cout << message << " (y/n): ";
        cin >> c;
        return c == 'y' || c == 'Y';
    }

public:
    DormitorySystem(const string& fname = "dormitories.csv") : filename(fname) {
        loadFromFile();
    }

    ~DormitorySystem() {
        saveToFile();
    }

    void addDormitory() {
        string building, room;
        int beds;
        cout << "请输入楼栋: ";
        cin.ignore();
        getline(cin, building);
        cout << "请输入寝室号: ";
        getline(cin, room);
        cout << "请输入床位数: ";
        cin >> beds;
        if (beds <= 0) {
            cout << "床位数必须大于0！" << endl;
            return;
        }

        dormitories.push_back(Dormitory(building, room, beds));
        cout << "添加成功！" << endl;
    }

    void addSampleData() {
        Dormitory d1("A栋", "101", 4);
        d1.addResident(Student("2021001", "张三", "计算机学院"));
        d1.addResident(Student("2021002", "李四", "计算机学院"));
        dormitories.push_back(d1);

        Dormitory d2("A栋", "102", 4);
        d2.addResident(Student("2021003", "王五", "电子学院"));
        dormitories.push_back(d2);

        Dormitory d3("B栋", "201", 6);
        d3.addResident(Student("2021004", "赵六", "管理学院"));
        d3.addResident(Student("2021005", "孙七", "管理学院"));
        dormitories.push_back(d3);
        cout << "已添加示例数据！" << endl;
    }

    void deleteDormitory() {
        string building, room;
        cout << "请输入楼栋: ";
        cin.ignore();
        getline(cin, building);
        cout << "请输入寝室号: ";
        getline(cin, room);

        auto it = find_if(dormitories.begin(), dormitories.end(),
            [&building, &room](const Dormitory& d) {
                return d.getBuilding() == building && d.getRoom() == room;
            });

        if (it != dormitories.end()) {
            if (confirmAction("确认删除该宿舍？")) {
                dormitories.erase(it);
                cout << "删除成功！" << endl;
            }
        } else {
            cout << "未找到该宿舍！" << endl;
        }
    }

    void checkIn() {
        string id, name, college, building, room;
        cout << "请输入学号: ";
        cin.ignore();
        getline(cin, id);
        if (!isValidStudentId(id)) {
            cout << "学号无效！" << endl;
            return;
        }
        cout << "请输入姓名: ";
        getline(cin, name);
        cout << "请输入学院: ";
        getline(cin, college);
        cout << "请输入楼栋: ";
        getline(cin, building);
        cout << "请输入寝室号: ";
        getline(cin, room);

        for (auto& d : dormitories) {
            if (d.getBuilding() == building && d.getRoom() == room) {
                if (d.addResident(Student(id, name, college))) {
                    cout << "入住成功！" << endl;
                } else {
                    cout << "该寝室已满！" << endl;
                }
                return;
            }
        }
        cout << "未找到该寝室！" << endl;
    }

    void checkOut() {
        string id;
        cout << "请输入要退宿的学生学号: ";
        cin.ignore();
        getline(cin, id);

        for (auto& d : dormitories) {
            if (d.hasResident(id)) {
                d.removeResident(id);
                cout << "退宿成功！" << endl;
                return;
            }
        }
        cout << "未找到该学生！" << endl;
    }

    void changeRoom() {
        string id, newBuilding, newRoom;
        cout << "请输入要调宿的学生学号: ";
        cin.ignore();
        getline(cin, id);
        cout << "请输入目标楼栋: ";
        getline(cin, newBuilding);
        cout << "请输入目标寝室号: ";
        getline(cin, newRoom);

        Student studentToMove;
        bool found = false;
        for (auto& d : dormitories) {
            if (d.hasResident(id)) {
                auto it = find_if(d.getResidents().begin(), d.getResidents().end(),
                    [&id](const Student& s) { return s.getStudentId() == id; });
                studentToMove = *it;
                d.removeResident(id);
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "未找到该学生！" << endl;
            return;
        }

        for (auto& d : dormitories) {
            if (d.getBuilding() == newBuilding && d.getRoom() == newRoom) {
                if (d.addResident(studentToMove)) {
                    cout << "调宿成功！" << endl;
                } else {
                    cout << "目标寝室已满！" << endl;
                }
                return;
            }
        }
        cout << "未找到目标寝室！" << endl;
    }

    void queryByStudentId() const {
        string id;
        cout << "请输入学号: ";
        cin.ignore();
        getline(cin, id);

        for (const auto& d : dormitories) {
            if (d.hasResident(id)) {
                cout << "该学生住在: " << d.getBuilding() << " " << d.getRoom() << endl;
                for (const auto& s : d.getResidents()) {
                    if (s.getStudentId() == id) {
                        s.displayDetail();
                        return;
                    }
                }
            }
        }
        cout << "未找到该学生！" << endl;
    }

    void queryByBuilding() const {
        string building;
        cout << "请输入楼栋: ";
        cin.ignore();
        getline(cin, building);

        bool found = false;
        for (const auto& d : dormitories) {
            if (d.getBuilding() == building) {
                d.display();
                found = true;
            }
        }
        if (!found) cout << "未找到该楼栋！" << endl;
    }

    void queryByRoom() const {
        string building, room;
        cout << "请输入楼栋: ";
        cin.ignore();
        getline(cin, building);
        cout << "请输入寝室号: ";
        getline(cin, room);

        for (const auto& d : dormitories) {
            if (d.getBuilding() == building && d.getRoom() == room) {
                d.display();
                return;
            }
        }
        cout << "未找到该寝室！" << endl;
    }

    void queryVacancy() const {
        cout << left << setw(10) << "楼栋" << setw(10) << "寝室"
             << setw(8) << "总床位" << setw(10) << "空床位" << endl;
        cout << string(38, '-') << endl;
        for (const auto& d : dormitories) {
            if (d.hasVacancy()) {
                cout << left << setw(10) << d.getBuilding()
                     << setw(10) << d.getRoom()
                     << setw(8) << d.getBedCount()
                     << setw(10) << d.getVacancyCount() << endl;
            }
        }
    }

    void inputUtilityFees() {
        string building, room;
        double water, electricity;
        cout << "请输入楼栋: ";
        cin.ignore();
        getline(cin, building);
        cout << "请输入寝室号: ";
        getline(cin, room);

        for (auto& d : dormitories) {
            if (d.getBuilding() == building && d.getRoom() == room) {
                cout << "请输入水费: ";
                cin >> water;
                cout << "请输入电费: ";
                cin >> electricity;
                if (water < 0 || electricity < 0) {
                    cout << "费用不能为负数！" << endl;
                    return;
                }
                d.setUtilityFees(water, electricity);
                cout << "录入成功！人均费用: " << d.perCapitaFee() << " 元" << endl;
                return;
            }
        }
        cout << "未找到该寝室！" << endl;
    }

    void displayAll() const {
        if (dormitories.empty()) {
            cout << "暂无宿舍信息！" << endl;
            return;
        }
        cout << left << setw(10) << "楼栋" << setw(10) << "寝室" << setw(8) << "床位数"
             << setw(10) << "已住" << setw(10) << "状态"
             << setw(12) << "水费" << setw(12) << "电费" << setw(12) << "人均" << endl;
        cout << string(86, '-') << endl;
        for (const auto& d : dormitories) {
            d.display();
        }
    }

    void statistics() const {
        if (dormitories.empty()) {
            cout << "暂无宿舍信息！" << endl;
            return;
        }
        int totalBeds = 0;
        int totalResidents = 0;
        double totalWater = 0;
        double totalElectricity = 0;
        map<string, int> buildingCount;
        for (const auto& d : dormitories) {
            totalBeds += d.getBedCount();
            totalResidents += d.getResidentCount();
            totalWater += d.getWaterFee();
            totalElectricity += d.getElectricityFee();
            buildingCount[d.getBuilding()] += d.getResidentCount();
        }
        cout << "\n宿舍统计：" << endl;
        cout << "宿舍总数: " << dormitories.size() << endl;
        cout << "总床位数: " << totalBeds << endl;
        cout << "入住人数: " << totalResidents << endl;
        cout << "空床位数: " << totalBeds - totalResidents << endl;
        cout << "总水费: " << totalWater << " 元" << endl;
        cout << "总电费: " << totalElectricity << " 元" << endl;
        cout << "楼栋入住分布：" << endl;
        for (const auto& pair : buildingCount) {
            cout << "  " << pair.first << ": " << pair.second << "人" << endl;
        }
    }

    void saveToFile() const {
        ofstream out(filename);
        if (!out) {
            cout << "保存文件失败！" << endl;
            return;
        }
        out << "楼栋,寝室,床位数,水费,电费,学生信息" << endl;
        for (const auto& d : dormitories) {
            out << d.toCSV() << endl;
        }
        out.close();
    }

    void loadFromFile() {
        ifstream in(filename);
        if (!in) return;
        dormitories.clear();
        string header;
        getline(in, header);
        string line;
        while (getline(in, line)) {
            if (line.empty()) continue;
            Dormitory d;
            d.fromCSV(line);
            dormitories.push_back(d);
        }
        in.close();
    }
};

void showMenu() {
    cout << "\n======== 宿舍信息管理程序 ========" << endl;
    cout << "1. 添加宿舍" << endl;
    cout << "2. 删除宿舍" << endl;
    cout << "3. 学生入住" << endl;
    cout << "4. 学生退宿" << endl;
    cout << "5. 学生调宿" << endl;
    cout << "6. 按学号查询" << endl;
    cout << "7. 按楼栋查询" << endl;
    cout << "8. 按寝室查询" << endl;
    cout << "9. 查询空床位" << endl;
    cout << "10. 水电费录入" << endl;
    cout << "11. 显示所有宿舍" << endl;
    cout << "12. 统计信息" << endl;
    cout << "13. 添加示例数据" << endl;
    cout << "0. 退出系统" << endl;
    cout << "====================================" << endl;
    cout << "请选择操作: ";
}

int main() {
    DormitorySystem system;
    int choice;

    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1: system.addDormitory(); break;
            case 2: system.deleteDormitory(); break;
            case 3: system.checkIn(); break;
            case 4: system.checkOut(); break;
            case 5: system.changeRoom(); break;
            case 6: system.queryByStudentId(); break;
            case 7: system.queryByBuilding(); break;
            case 8: system.queryByRoom(); break;
            case 9: system.queryVacancy(); break;
            case 10: system.inputUtilityFees(); break;
            case 11: system.displayAll(); break;
            case 12: system.statistics(); break;
            case 13: system.addSampleData(); break;
            case 0: cout << "感谢使用，再见！" << endl; break;
            default: cout << "无效选择，请重新输入！" << endl;
        }
    } while (choice != 0);

    return 0;
}
