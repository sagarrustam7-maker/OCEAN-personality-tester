#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <fstream>
#include <iomanip>

struct Question {
    int id;
    std::string text;
    int trait;     // 1: Extraversion, 2: Agreeableness, 3: Conscientiousness,
                   // 4: Emotional Stability, 5: Openness/Intellect
    int direction; // +1 for positive (+), -1 for reverse-scored (-)
};

int getValidatedInput(int minVal, int maxVal) {
    int choice;
    while (true) {
        std::cout << "Your answer (" << minVal << "-" << maxVal << "): ";
        if (std::cin >> choice && choice >= minVal && choice <= maxVal) {
            return choice;
        }
        std::cout << "  [!] Invalid input. Please enter a number from " << minVal << " to " << maxVal << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string getLevel(int rawScore) {
    // Raw score range is 10 to 50
    if (rawScore <= 23) return "Low";
    if (rawScore <= 36) return "Moderate";
    return "High";
}

std::string makeBar(int rawScore, int width = 20) {
    int percent = ((rawScore - 10) * 100) / 40;
    int filled = (percent * width) / 100;
    std::string bar = "[";
    for (int i = 0; i < width; ++i) {
        bar += (i < filled) ? '#' : '-';
    }
    bar += "]";
    return bar;
}

int main() {
    const std::vector<Question> questions = {
        {1,  "Am the life of the party.", 1, +1},
        {2,  "Feel little concern for others.", 2, -1},
        {3,  "Am always prepared.", 3, +1},
        {4,  "Get stressed out easily.", 4, -1},
        {5,  "Have a rich vocabulary.", 5, +1},
        {6,  "Don't talk a lot.", 1, -1},
        {7,  "Am interested in people.", 2, +1},
        {8,  "Leave my belongings around.", 3, -1},
        {9,  "Am relaxed most of the time.", 4, +1},
        {10, "Have difficulty understanding abstract ideas.", 5, -1},
        {11, "Feel comfortable around people.", 1, +1},
        {12, "Insult people.", 2, -1},
        {13, "Pay attention to details.", 3, +1},
        {14, "Worry about things.", 4, -1},
        {15, "Have a vivid imagination.", 5, +1},
        {16, "Keep in the background.", 1, -1},
        {17, "Sympathize with others' feelings.", 2, +1},
        {18, "Make a mess of things.", 3, -1},
        {19, "Seldom feel blue.", 4, +1},
        {20, "Am not interested in abstract ideas.", 5, -1},
        {21, "Start conversations.", 1, +1},
        {22, "Am not interested in other people's problems.", 2, -1},
        {23, "Get chores done right away.", 3, +1},
        {24, "Am easily disturbed.", 4, -1},
        {25, "Have excellent ideas.", 5, +1},
        {26, "Have little to say.", 1, -1},
        {27, "Have a soft heart.", 2, +1},
        {28, "Often forget to put things back in their proper place.", 3, -1},
        {29, "Get upset easily.", 4, -1},
        {30, "Do not have a good imagination.", 5, -1},
        {31, "Talk to a lot of different people at parties.", 1, +1},
        {32, "Am not really interested in others.", 2, -1},
        {33, "Like order.", 3, +1},
        {34, "Change my mood a lot.", 4, -1},
        {35, "Am quick to understand things.", 5, +1},
        {36, "Don't like to draw attention to myself.", 1, -1},
        {37, "Take time out for others.", 2, +1},
        {38, "Shirk my duties.", 3, -1},
        {39, "Have frequent mood swings.", 4, -1},
        {40, "Use difficult words.", 5, +1},
        {41, "Don't mind being the center of attention.", 1, +1},
        {42, "Feel others' emotions.", 2, +1},
        {43, "Follow a schedule.", 3, +1},
        {44, "Get irritated easily.", 4, -1},
        {45, "Spend time reflecting on things.", 5, +1},
        {46, "Am quiet around strangers.", 1, -1},
        {47, "Make people feel at ease.", 2, +1},
        {48, "Am exacting in my work.", 3, +1},
        {49, "Often feel blue.", 4, -1},
        {50, "Am full of ideas.", 5, +1}
    };

    // Index 1..5 used directly for clarity (index 0 unused)
    int totals[6] = {0, 0, 0, 0, 0, 0};

    std::cout << "====================================================\n";
    std::cout << "         BIG FIVE (OCEAN) PERSONALITY TEST          \n";
    std::cout << "====================================================\n\n";

    std::string participantName;
    do {
        std::cout << "Enter your name: ";
        std::getline(std::cin, participantName);
        if (participantName.empty()) {
            std::cout << "  [!] Name cannot be empty.\n";
        }
    } while (participantName.empty());

    std::cout << "\nRULES:\n";
    std::cout << "Describe yourself as you generally are now, not as\n";
    std::cout << "you wish to be in the future. Rate each statement\n";
    std::cout << "from 1 to 5:\n\n";
    std::cout << "  1 = Very Inaccurate\n";
    std::cout << "  2 = Moderately Inaccurate\n";
    std::cout << "  3 = Neither Accurate Nor Inaccurate\n";
    std::cout << "  4 = Moderately Accurate\n";
    std::cout << "  5 = Very Accurate\n\n";
    std::cout << "Press Enter to begin...";
    std::cin.get();
    std::cout << "\n";

    // Ask questions line by line
    for (size_t i = 0; i < questions.size(); ++i) {
        const Question& q = questions[i];
        std::cout << "[" << q.id << "/50] " << q.text << "\n";
        int answer = getValidatedInput(1, 5);

        int scored = (q.direction == 1) ? answer : (6 - answer);
        totals[q.trait] += scored;
        std::cout << "\n";
    }

    const std::string names[6] = {
        "",
        "Extraversion (E)",
        "Agreeableness (A)",
        "Conscientiousness (C)",
        "Emotional Stability (Inv. N)",
        "Openness / Intellect (O)"
    };

    std::cout << "====================================================\n";
    std::cout << "                 YOUR OCEAN RESULTS                 \n";
    std::cout << "====================================================\n\n";
    std::cout << "Name: " << participantName << "\n\n";

    for (int t = 1; t <= 5; ++t) {
        int raw = totals[t];
        int percent = ((raw - 10) * 100) / 40;
        std::cout << std::left << std::setw(30) << names[t]
                  << makeBar(raw) << " "
                  << std::setw(3) << percent << "% ("
                  << raw << "/50 - " << getLevel(raw) << ")\n";
    }

    int neuroticismRaw = 60 - totals[4];
    int neuroticismPct = ((neuroticismRaw - 10) * 100) / 40;
    std::cout << "\n* Note: Neuroticism (N) is the inverse of Emotional Stability.\n";
    std::cout << "  Your Neuroticism score: " << neuroticismRaw << "/50 ("
              << neuroticismPct << "% - " << getLevel(neuroticismRaw) << ")\n\n";

    // Optional: save report to file
    char saveChoice;
    std::cout << "Disclaimer: The test is an estimate and not a strict evaluation of you.\n";
    std::cout << "Save these results to 'ocean_results.txt'? (y/n): ";
    std::cin >> saveChoice;

    if (saveChoice == 'y' || saveChoice == 'Y') {
        std::ofstream out("ocean_results.txt", std::ios::app);
        if (out.is_open()) {
            out << "Name: " << participantName << "\n";
            out << "BIG FIVE (OCEAN) PERSONALITY TEST RESULTS\n";
            out << "-----------------------------------------\n";
            for (int t = 1; t <= 5; ++t) {
                int raw = totals[t];
                int percent = ((raw - 10) * 100) / 40;
                out << names[t] << ": " << raw << "/50 (" << percent << "% - " << getLevel(raw) << ")\n";
            }
            out << "Neuroticism (inverse of Emotional Stability): "
                << neuroticismRaw << "/50 (" << neuroticismPct << "% - " << getLevel(neuroticismRaw) << ")\n";
            out << "-----------------------------------------\n\n";
            out.close();
            std::cout << "Saved to ocean_results.txt!\n";
        } else {
            std::cout << "[!] Could not create file.\n";
        }
    }

    return 0;
}
