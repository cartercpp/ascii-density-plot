#include <iostream>
#include <format>
#include <vector>
#include <ranges>
#include <algorithm>
#include <cmath>

int main()
{
    constexpr int rows = 80,
                  columns = 120;

    constexpr double minX = 0,
                     maxX = 10,
                     minY = 0,
                     maxY = 10;

    std::vector<double> outputs;
    outputs.reserve(rows * columns);

    auto denormalize = [](double percent, double minValue, double maxValue)
    {
        return minValue + percent * (maxValue - minValue);
    };

    for (int row = 0; row < rows; ++row)
    {
        const int realRow = rows - 1 - row;
        const double yValue = denormalize(realRow / (rows - 1.0), minY, maxY);

        for (int column = 0; column < columns; ++column)
        {
            const double xValue = denormalize(column / (columns - 1.0), minX, maxX);
            outputs.emplace_back(std::sin(xValue * yValue));
        }
    }

    auto changeColor = [](int red, int green, int blue)
    {
        std::cout << std::format("\033[38;2;{};{};{}m", red, green, blue);
    };

    auto moveCursor = [](int row, int column)
    {
        std::cout << std::format("\033[{};{}H", row + 1, column + 1);
    };

    constexpr int minIntensity = 150,
                  maxIntensity = 255;

    const double minOutput = std::ranges::min(outputs),
                 maxOutput = std::ranges::max(outputs);

    std::cout << "\033[?25l"; // cursor off
    std::cout << "\033[2J"; // clear screen
    moveCursor(0, 0);
    std::cout << "sin(x * y):\n";
    for (int row = 0; row < rows; ++row)
    {
        for (int column = 0; column < columns; ++column)
        {
            const double output = outputs[row * columns + column],
                         normalizedOutput = (output - minOutput) / (maxOutput - minOutput);

            const int n = static_cast<int>(denormalize(normalizedOutput, minIntensity, maxIntensity));
            changeColor(0, n, n);
            std::cout << 'o';
        }

        std::cout << '\n';
    }
    std::cout << "\033[?25h"; // cursor on
}