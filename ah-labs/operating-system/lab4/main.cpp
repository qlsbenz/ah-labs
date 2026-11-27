#include <algorithm>
#include <cassert>
#include <chrono>
#include <condition_variable>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <random>
#include <string>
#include <thread>
#include <vector>

using namespace std::chrono_literals;

enum class Direction { NorthToSouth, SouthToNorth };

const char* directionName(Direction direction) {
    return direction == Direction::NorthToSouth ? "север -> юг" : "юг -> север";
}

class Bridge {
public:
    explicit Bridge(int totalCars) : totalCars_(totalCars) {}

    void cross(int id, Direction direction, std::chrono::milliseconds travelTime) {
        {
            std::unique_lock<std::mutex> lock(mutex_);
            log("Автомобиль " + std::to_string(id) + " подъехал: " + directionName(direction));
            if (clearing_ || greenDirection_ != direction) {
                log("Автомобиль " + std::to_string(id) + " ждет зеленого света");
            }

            // wait освобождает mutex на время ожидания и проверяет условие
            // повторно после пробуждения (в том числе ложного).
            changed_.wait(lock, [&] {
                return !clearing_ && greenDirection_ == direction;
            });

            assert(onBridge_ == 0 || bridgeDirection_ == direction);
            bridgeDirection_ = direction;
            ++onBridge_;
            maxOnBridge_ = std::max(maxOnBridge_, onBridge_);
            log("Автомобиль " + std::to_string(id) + " въехал: " + directionName(direction) +
                ". На мосту: " + std::to_string(onBridge_));
        }

        // Проезд выполняется без блокировки: несколько машин едут параллельно.
        std::this_thread::sleep_for(travelTime);

        {
            std::lock_guard<std::mutex> lock(mutex_);
            assert(onBridge_ > 0 && bridgeDirection_ == direction);
            --onBridge_;
            ++finishedCars_;
            log("Автомобиль " + std::to_string(id) + " съехал: " + directionName(direction) +
                ". На мосту: " + std::to_string(onBridge_));
        }
        changed_.notify_all();
    }

    void controlLights(std::chrono::milliseconds greenTime) {
        std::unique_lock<std::mutex> lock(mutex_);
        logLights();

        while (finishedCars_ < totalCars_) {
            // Уведомления от автомобилей не сокращают длительность фазы.
            if (changed_.wait_for(lock, greenTime, [&] {
                    return finishedCars_ == totalCars_;
                })) {
                break;
            }

            // Сначала закрываем оба въезда, затем ждем освобождения моста.
            // Иначе встречные машины могли бы въехать при смене зеленого.
            clearing_ = true;
            log("Светофоры: север КРАСНЫЙ, юг КРАСНЫЙ. Освобождение моста");
            changed_.wait(lock, [&] { return onBridge_ == 0; });
            if (finishedCars_ == totalCars_) {
                break;
            }

            greenDirection_ = greenDirection_ == Direction::NorthToSouth
                                  ? Direction::SouthToNorth
                                  : Direction::NorthToSouth;
            clearing_ = false;
            logLights();
            changed_.notify_all();
        }

        clearing_ = true;
        log("Движение завершено. Оба светофора КРАСНЫЕ");
        log("Проехало автомобилей: " + std::to_string(finishedCars_) +
            ". Максимум одновременно на мосту: " + std::to_string(maxOnBridge_));
    }

private:
    // Все обращения к состоянию моста и вывод выполняются под одним mutex.
    void log(const std::string& message) const {
        const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - start_);
        std::cout << '[' << std::setw(5) << elapsed.count() << " мс] " << message << '\n';
    }

    void logLights() const {
        if (greenDirection_ == Direction::NorthToSouth) {
            log("Светофоры: север ЗЕЛЕНЫЙ, юг КРАСНЫЙ");
        } else {
            log("Светофоры: север КРАСНЫЙ, юг ЗЕЛЕНЫЙ");
        }
    }

    std::mutex mutex_;
    std::condition_variable changed_;
    Direction greenDirection_ = Direction::NorthToSouth;
    Direction bridgeDirection_ = Direction::NorthToSouth;
    bool clearing_ = false;
    int onBridge_ = 0;
    int finishedCars_ = 0;
    int maxOnBridge_ = 0;
    const int totalCars_;
    const std::chrono::steady_clock::time_point start_ = std::chrono::steady_clock::now();
};

int main() {
    constexpr int carCount = 24;
    constexpr auto greenTime = 1500ms;

    std::mt19937 random(std::random_device{}());
    std::uniform_int_distribution<int> arrivalDelay(100, 400);
    std::uniform_int_distribution<int> travelTime(600, 1000);
    std::uniform_int_distribution<int> directionChoice(0, 1);

    Bridge bridge(carCount);
    std::vector<std::thread> cars;
    cars.reserve(carCount);
    std::thread trafficLights(&Bridge::controlLights, &bridge, greenTime);

    for (int id = 1; id <= carCount; ++id) {
        std::this_thread::sleep_for(std::chrono::milliseconds(arrivalDelay(random)));
        const auto direction = directionChoice(random) == 0
                                   ? Direction::NorthToSouth
                                   : Direction::SouthToNorth;
        const auto duration = std::chrono::milliseconds(travelTime(random));
        cars.emplace_back(&Bridge::cross, &bridge, id, direction, duration);
    }

    for (auto& car : cars) {
        car.join();
    }
    trafficLights.join();
    return 0;
}
