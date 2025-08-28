#include <iostream>
#include <random>
#include <chrono>
#include <iomanip>

// Функция для проведения одного цикла до успеха с pity timer
int singleAttempt(std::mt19937& gen) {
    const int INITIAL_CHANCE = 200;
    int current_chance = INITIAL_CHANCE;
    int attempts = 0;
    
    while (true) {
        attempts++;
        std::uniform_int_distribution<> dis(1, current_chance);
        
        if (dis(gen) == 1) {
            break;
        }
        
        if (current_chance > 1) {
            current_chance--;
        }
    }
    
    return attempts;
}

// Функция для проведения одного цикла до успеха без pity timer (фиксированный шанс 1:100)
int singleAttemptNoPity(std::mt19937& gen) {
    const int FIXED_CHANCE = 100;
    int attempts = 0;
    
    while (true) {
        attempts++;
        std::uniform_int_distribution<> dis(1, FIXED_CHANCE);
        
        if (dis(gen) == 1) {
            break;
        }
    }
    
    return attempts;
}

// Функция для анализа групп с заданным размером (с pity timer)
void analyzeGroupsWithSize(std::mt19937& gen, int groups, int attemptsPerGroup, const std::string& description) {
    std::cout << "\n" << description << std::endl;
    std::cout << std::fixed << std::setprecision(2);
    
    for (int group = 1; group <= groups; group++) {
        long long group_total = 0;
        
        for (int attempt = 0; attempt < attemptsPerGroup; attempt++) {
            group_total += singleAttempt(gen);
        }
        
        double group_average = static_cast<double>(group_total) / attemptsPerGroup;
        std::cout << "Группа " << group << ": " << group_average << " попыток в среднем" << std::endl;
    }
}

// Функция для анализа групп без pity timer
void analyzeGroupsNoPity(std::mt19937& gen, int groups, int attemptsPerGroup, const std::string& description) {
    std::cout << "\n" << description << std::endl;
    std::cout << std::fixed << std::setprecision(2);
    
    for (int group = 1; group <= groups; group++) {
        long long group_total = 0;
        
        for (int attempt = 0; attempt < attemptsPerGroup; attempt++) {
            group_total += singleAttemptNoPity(gen);
        }
        
        double group_average = static_cast<double>(group_total) / attemptsPerGroup;
        std::cout << "Группа " << group << ": " << group_average << " попыток в среднем" << std::endl;
    }
}

int main() {
    const int TRIALS = 1000000;
    const int INITIAL_CHANCE = 200;
    
    std::random_device rd;
    std::mt19937 gen(rd());
    
    std::cout << "🎯 ТЕСТ PITY TIMER 1:200 (шанс уменьшается с 1/200 до 1/1)" << std::endl;
    std::cout << "(каждая попытка: рандом 1-200, если выпало 1 - успех, иначе шанс уменьшается на 1)" << std::endl;
    
    // Сначала выполняем анализ разных групп с pity timer
    analyzeGroupsWithSize(gen, 5, 50, "📊 Тест больших выборок: 5 групп по 50 циклов до успеха каждая");
    analyzeGroupsWithSize(gen, 5, 10, "📈 Тест средних выборок: 5 групп по 10 циклов до успеха каждая"); 
    analyzeGroupsWithSize(gen, 5, 5, "📉 Тест малых выборок: 5 групп по 5 циклов до успеха каждая");
    
    // Основной тест с pity timer
    std::cout << "\n💯 Основной тест: 1,000,000 циклов до успеха для точного среднего" << std::endl;
    
    long long total_attempts = 0;
    
    for (int trial = 0; trial < TRIALS; trial++) {
        total_attempts += singleAttempt(gen);
    }
    
    double average = static_cast<double>(total_attempts) / TRIALS;
    
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Средний результат за " << TRIALS << " попыток: " << average << " попыток" << std::endl;
    
    // ТЕСТЫ БЕЗ PITY TIMER
    std::cout << "\n\n🎲 ТЕСТ БЕЗ PITY TIMER 1:100 (фиксированный шанс 1/100)" << std::endl;
    std::cout << "(каждая попытка: рандом 1-100, если выпало 1 - успех, шанс не меняется)" << std::endl;
    
    // Анализ групп без pity timer
    analyzeGroupsNoPity(gen, 5, 50, "📊 Тест больших выборок: 5 групп по 50 циклов до успеха каждая");
    analyzeGroupsNoPity(gen, 5, 10, "📈 Тест средних выборок: 5 групп по 10 циклов до успеха каждая");
    analyzeGroupsNoPity(gen, 5, 5, "📉 Тест малых выборок: 5 групп по 5 циклов до успеха каждая");
    
    // Основной тест без pity timer  
    std::cout << "\n💯 Основной тест: 1,000,000 циклов до успеха для точного среднего" << std::endl;
    
    long long total_attempts_no_pity = 0;
    
    for (int trial = 0; trial < TRIALS; trial++) {
        total_attempts_no_pity += singleAttemptNoPity(gen);
    }
    
    double average_no_pity = static_cast<double>(total_attempts_no_pity) / TRIALS;
    
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Средний результат за " << TRIALS << " попыток: " << average_no_pity << " попыток" << std::endl;
    
    return 0;
}