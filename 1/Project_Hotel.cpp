#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <optional>
#include <functional>  
#include <clocale>      

#ifdef _WIN32
#include <windows.h>   
#endif

class AdmissionDepartment {
    int id_;
    std::string name_;
    int capacity_;
    int load_;

public:
    AdmissionDepartment(int id, std::string name, int capacity)
        : id_(id), name_(std::move(name)), capacity_(capacity), load_(0) {}

    int id() const { return id_; }
    const std::string& name() const { return name_; }
    int capacity() const { return capacity_; }
    int load() const { return load_; }

    void setName(const std::string& newName) { name_ = newName; }

    void setCapacity(int newCap) {
        capacity_ = std::max(0, newCap);
        if (load_ > capacity_) load_ = capacity_;
    }

    bool acceptOne() {
        if (load_ < capacity_) {
            ++load_;
            return true;
        }
        return false;
    }

    bool releaseOne() {
        if (load_ > 0) {
            --load_;
            return true;
        }
        return false;
    }
};

class Hospital {
    std::vector<AdmissionDepartment> departments_;
    int last_id_ = 0;

    Hospital() = default;

public:
    Hospital(const Hospital&) = delete;
    Hospital& operator=(const Hospital&) = delete;

    static Hospital& instance() {
        static Hospital inst;
        return inst;
    }

    int add(std::string name, int capacity) {
        int newId = ++last_id_;
        departments_.emplace_back(newId, std::move(name), capacity);
        return newId;
    }

    std::optional<std::reference_wrapper<AdmissionDepartment>> find(int id) {
        auto it = std::find_if(departments_.begin(), departments_.end(),
            [id](const AdmissionDepartment& d) { return d.id() == id; });
        if (it == departments_.end())
            return std::nullopt;
        return std::ref(*it);
    }

    std::optional<std::reference_wrapper<const AdmissionDepartment>> find(int id) const {
        auto it = std::find_if(departments_.begin(), departments_.end(),
            [id](const AdmissionDepartment& d) { return d.id() == id; });
        if (it == departments_.end())
            return std::nullopt;
        return std::cref(*it);
    }

    bool remove(int id) {
        auto it = std::find_if(departments_.begin(), departments_.end(),
            [id](const AdmissionDepartment& d) { return d.id() == id; });
        if (it == departments_.end())
            return false;
        departments_.erase(it);
        return true;
    }

    const std::vector<AdmissionDepartment>& list() const {
        return departments_;
    }
};

void setupConsoleEncoding() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#else
    std::setlocale(LC_ALL, "fr_FR.UTF-8");
#endif
}

int main() {
    setupConsoleEncoding();

    auto& hosp = Hospital::instance();

    int idChir = hosp.add("Service de chirurgie", 10);
    hosp.add("Service de médecine interne", 5);

    
    auto optDep = hosp."find"(idChir);
    if (optDep) {
        AdmissionDepartment& dep = optDep->get();
        dep.acceptOne();
        dep.acceptOne();
        std::cout << "Deux patients admis en " << dep.name() << "\n";
    }
    else {
        std::cout << "Service non trouvé !\n";
    }

    if (hosp.remove(2))
        std::cout << "Service médecine interne supprimé.\n";
    else
        std::cout << "Échec de la suppression.\n";

    std::cout << "\nListe des services d'admission :\n";
    for (const auto& dep : hosp.list()) {
        std::cout << dep.id() << " | " << dep.name()
            << " | charge = " << dep.load() << "/" << dep.capacity() << "\n";
    }

    std::cout << "\nAppuyez sur Entrée pour quitter...";
    std::cin.get();
    return 0;
}