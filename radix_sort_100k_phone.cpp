#include <iostream>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <random>
#include <chrono>

// 生成10万个随机手机号
void generatePhoneNumbers(std::vector<long long>& phone_numbers, int count) {
    std::vector<int> prefixes = {139, 138, 137, 136, 135, 158, 155, 156, 188, 189};
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<long long> dist_suffix(10000000, 99999999);
    std::uniform_int_distribution<int> dist_prefix(0, prefixes.size() - 1);

    for (int i = 0; i < count; ++i) {
        int prefix = prefixes[dist_prefix(gen)];
        long long suffix = dist_suffix(gen);
        long long phone = prefix * 100000000LL + suffix;
        phone_numbers.push_back(phone);
    }
}

// 获取某个数字的第d位（从低到高，d=0为个位）
int getDigit(long long num, int d) {
    while (d--) num /= 10;
    return num % 10;
}

// 基数排序
void radixSort(std::vector<long long>& nums) {
    int maxDigit = 0;
    long long maxNum = *std::max_element(nums.begin(), nums.end());
    while (maxNum) {
        maxDigit++;
        maxNum /= 10;
    }
    int n = nums.size();
    std::vector<long long> buf(n);
    for (int d = 0; d < maxDigit; ++d) {
        std::vector<int> count(10, 0);
        for (int i = 0; i < n; ++i)
            count[getDigit(nums[i], d)]++;
        for (int i = 1; i < 10; ++i)
            count[i] += count[i-1];
        for (int i = n-1; i >= 0; --i) {
            int digit = getDigit(nums[i], d);
            buf[--count[digit]] = nums[i];
        }
        nums = buf;
    }
}

int main() {
    const int N = 100000; // 10万个手机号码
    std::vector<long long> phone_numbers;
    phone_numbers.reserve(N);
    generatePhoneNumbers(phone_numbers, N);

    std::cout << "排序前前10个手机号：" << std::endl;
    for (int i = 0; i < 10; ++i)
        std::cout << std::setw(11) << phone_numbers[i] << std::endl;

    // 计时开始
    auto start = std::chrono::high_resolution_clock::now();
    radixSort(phone_numbers);
    // 计时结束
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed = end - start;

    std::cout << "\n排序后前10个手机号：" << std::endl;
    for (int i = 0; i < 10; ++i)
        std::cout << std::setw(11) << phone_numbers[i] << std::endl;

    std::cout << "\n总数量: " << phone_numbers.size() << std::endl;
    std::cout << "排序耗时: " << elapsed.count() << " 毫秒" << std::endl;

    return 0;
}
