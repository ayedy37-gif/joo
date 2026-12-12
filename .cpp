#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

struct Donor {
    string id;
    string name;
    string phone;
    string bloodType;
};

struct BloodUnit {
    string sampleId;
    string donorId;
    string bloodType;
    int units;
};

const string DATA_FILE = "blood_bank_data.txt";
const vector<string> BLOOD_TYPES = {
    "A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"
};

bool validBloodType(const string& bloodType) {
    for (const string& type : BLOOD_TYPES) {
        if (bloodType == type) {
            return true;
        }
    }
    return false;
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool donorExists(const vector<Donor>& donors, const string& donorId) {
    for (const Donor& donor : donors) {
        if (donor.id == donorId) {
            return true;
        }
    }
    return false;
}

bool sampleExists(const vector<BloodUnit>& samples, const string& sampleId) {
    for (const BloodUnit& sample : samples) {
        if (sample.sampleId == sampleId) {
            return true;
        }
    }
    return false;
}

void saveData(const vector<Donor>& donors, const vector<BloodUnit>& samples) {
    ofstream file(DATA_FILE);
    if (!file) {
        cout << "خطأ: تعذر فتح ملف البيانات للحفظ.\n";
        return;
    }

    file << "DONORS\n";
    for (const Donor& donor : donors) {
        file << donor.id << '|'
             << donor.name << '|'
             << donor.phone << '|'
             << donor.bloodType << '\n';
    }

    file << "SAMPLES\n";
    for (const BloodUnit& sample : samples) {
        file << sample.sampleId << '|'
             << sample.donorId << '|'
             << sample.bloodType << '|'
             << sample.units << '\n';
    }
}

void loadData(vector<Donor>& donors, vector<BloodUnit>& samples) {
    ifstream file(DATA_FILE);
    if (!file) {
        return;
    }

    string line;
    enum class Section { None, Donors, Samples };
    Section section = Section::None;

    while (getline(file, line)) {
        if (line == "DONORS") {
            section = Section::Donors;
            continue;
        }
        if (line == "SAMPLES") {
            section = Section::Samples;
            continue;
        }
        if (line.empty()) {
            continue;
        }

        vector<string> parts;
        size_t start = 0;
        while (true) {
            size_t pos = line.find('|', start);
            parts.push_back(line.substr(start, pos - start));
            if (pos == string::npos) {
                break;
            }
            start = pos + 1;
        }

        if (section == Section::Donors && parts.size() == 4) {
            donors.push_back({parts[0], parts[1], parts[2], parts[3]});
        } else if (section == Section::Samples && parts.size() == 4) {
            try {
                int units = stoi(parts[3]);
                samples.push_back({parts[0], parts[1], parts[2], units});
            } catch (...) {
            }
        }
    }
}

void addDonor(vector<Donor>& donors, const vector<BloodUnit>& samples) {
    Donor donor;
    cout << "\nرقم المتبرع: ";
    getline(cin, donor.id);

    if (donor.id.empty()) {
        cout << "رقم المتبرع لا يمكن أن يكون فارغًا.\n";
        return;
    }
    if (donorExists(donors, donor.id)) {
        cout << "يوجد متبرع بهذا الرقم بالفعل.\n";
        return;
    }

    cout << "اسم المتبرع: ";
    getline(cin, donor.name);
    cout << "رقم الهاتف: ";
    getline(cin, donor.phone);

    cout << "الفصيلة (A+, A-, B+, B-, AB+, AB-, O+, O-): ";
    getline(cin, donor.bloodType);

    if (!validBloodType(donor.bloodType)) {
        cout << "فصيلة الدم غير صالحة.\n";
        return;
    }

    donors.push_back(donor);
    saveData(donors, samples);
    cout << "تمت إضافة المتبرع بنجاح.\n";
}

void addSample(vector<Donor>& donors, vector<BloodUnit>& samples) {
    BloodUnit sample;
    cout << "\nرقم العينة: ";
    getline(cin, sample.sampleId);

    if (sample.sampleId.empty()) {
        cout << "رقم العينة لا يمكن أن يكون فارغًا.\n";
        return;
    }
    if (sampleExists(samples, sample.sampleId)) {
        cout << "يوجد عينة بهذا الرقم بالفعل.\n";
        return;
    }

    cout << "رقم المتبرع: ";
    getline(cin, sample.donorId);
    if (!donorExists(donors, sample.donorId)) {
        cout << "المتبرع غير موجود. أضف المتبرع أولًا.\n";
        return;
    }

    string donorType;
    for (const Donor& donor : donors) {
        if (donor.id == sample.donorId) {
            donorType = donor.bloodType;
            break;
        }
    }
    sample.bloodType = donorType;

    cout << "عدد الوحدات المأخوذة: ";
    cin >> sample.units;
    clearInput();

    if (sample.units <= 0) {
        cout << "عدد الوحدات يجب أن يكون أكبر من صفر.\n";
        return;
    }

    samples.push_back(sample);
    saveData(donors, samples);
    cout << "تمت إضافة العينة ووحدات فصيلة " << sample.bloodType << ".\n";
}

void showInventory(const vector<BloodUnit>& samples) {
    cout << "\nالمخزون الحالي:\n";
    cout << "------------------------\n";

    for (const string& type : BLOOD_TYPES) {
        int total = 0;
        for (const BloodUnit& sample : samples) {
            if (sample.bloodType == type) {
                total += sample.units;
            }
        }
        cout << type << ": " << total << " وحدة\n";
    }
}

void searchByBloodType(const vector<BloodUnit>& samples) {
    cout << "\nاكتب الفصيلة المطلوبة: ";
    string bloodType;
    getline(cin, bloodType);

    if (!validBloodType(bloodType)) {
        cout << "فصيلة الدم غير صالحة.\n";
        return;
    }

    int total = 0;
    cout << "\nعينات فصيلة " << bloodType << ":\n";
    for (const BloodUnit& sample : samples) {
        if (sample.bloodType == bloodType) {
            cout << "- رقم العينة: " << sample.sampleId
                 << "، رقم المتبرع: " << sample.donorId
                 << "، المتبقي: " << sample.units << " وحدة\n";
            total += sample.units;
        }
    }
    cout << "المجموع المتاح: " << total << " وحدة\n";
}

void dispenseBlood(vector<BloodUnit>& samples, const vector<Donor>& donors) {
    cout << "\nالفصيلة المطلوبة: ";
    string bloodType;
    getline(cin, bloodType);

    if (!validBloodType(bloodType)) {
        cout << "فصيلة الدم غير صالحة.\n";
        return;
    }

    int available = 0;
    for (const BloodUnit& sample : samples) {
        if (sample.bloodType == bloodType) {
            available += sample.units;
        }
    }

    cout << "المتاح حاليًا من " << bloodType << ": " << available << " وحدة\n";
    cout << "عدد الوحدات المطلوب سحبها: ";
    int requested;
    cin >> requested;
    clearInput();

    if (requested <= 0) {
        cout << "عدد الوحدات يجب أن يكون أكبر من صفر.\n";
        return;
    }
    if (requested > available) {
        cout << "الكمية المطلوبة غير متوفرة.\n";
        return;
    }

    for (BloodUnit& sample : samples) {
        if (requested == 0) {
            break;
        }
        if (sample.bloodType == bloodType && sample.units > 0) {
            int taken = min(requested, sample.units);
            sample.units -= taken;
            requested -= taken;
        }
    }

    saveData(donors, samples);
    cout << "تم سحب الوحدات وتحديث المخزون بنجاح.\n";
}

void listDonors(const vector<Donor>& donors) {
    cout << "\nقائمة المتبرعين:\n";
    if (donors.empty()) {
        cout << "لا يوجد متبرعون حاليًا.\n";
        return;
    }

    for (const Donor& donor : donors) {
        cout << "- " << donor.id << " | " << donor.name
             << " | " << donor.phone
             << " | " << donor.bloodType << '\n';
    }
}

int main() {
    vector<Donor> donors;
    vector<BloodUnit> samples;
    loadData(donors, samples);

    while (true) {
        cout << "\n===== نظام بنك الدم =====\n";
        cout << "1. إضافة متبرع\n";
        cout << "2. إضافة عينة دم\n";
        cout << "3. عرض المخزون\n";
        cout << "4. البحث حسب فصيلة الدم\n";
        cout << "5. سحب وحدات دم\n";
        cout << "6. عرض المتبرعين\n";
        cout << "7. خروج\n";
        cout << "اختيارك: ";

        int choice;
        if (!(cin >> choice)) {
            clearInput();
            cout << "اختيار غير صالح.\n";
            continue;
        }
        clearInput();

        switch (choice) {
            case 1:
                addDonor(donors, samples);
                break;
            case 2:
                addSample(donors, samples);
                break;
            case 3:
                showInventory(samples);
                break;
            case 4:
                searchByBloodType(samples);
                break;
            case 5:
                dispenseBlood(samples, donors);
                break;
            case 6:
                listDonors(donors);
                break;
            case 7:
                cout << "إلى اللقاء.\n";
                return 0;
            default:
                cout << "اختيار غير موجود.\n";
        }
    }
}
