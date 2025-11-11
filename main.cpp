#include <string>
#include <iostream>
#include <memory>


class Manager;
class Worker {
public:
    std::shared_ptr<Manager> manager_ptr;
    std::string name = "Worker";
    Worker() {
        std::cout << "Worker created" << std::endl;
    }

    ~Worker() {
        std::cout << "Worker freed" << std::endl;
    }
};


class Manager {
public:
    //std::shared_ptr<Worker> worker_ptr;
    std::weak_ptr<Worker> worker_ptr;
    std::string name = "Manager";
    Manager() {
        std::cout << "Manager created" << std::endl;
    }

    ~Manager() {
        std::cout << "Manager freed" << std::endl;
    }

    void worker_name() {
        std::shared_ptr<Worker> temp_worker = worker_ptr.lock();

        if (temp_worker) {
            std::cout << "Managers Worker name: " << temp_worker->name << std::endl;
        } else {
            std::cout << "Manager failed to lock worker " << std::endl;
        }
    }

};

int main() {
    std::shared_ptr<Worker> worker;
    std::shared_ptr<Manager> manager;

    {
        worker = std::make_shared<Worker>();
        manager = std::make_shared<Manager>();

        worker->manager_ptr = manager;
        manager->worker_ptr = worker;

        std::cout << "Worker count: " << worker.use_count() << std::endl;
        std::cout << "manager count: " << manager.use_count() << std::endl;

        manager->worker_name();
    }

    std::cout << " worker and manager out of scope" << std::endl;
    std::cout << "Worker count: " << worker.use_count() << std::endl;
    std::cout << "manager count: " << manager.use_count() << std::endl;

    manager->worker_name();

    return 0;
}
