#include "Day2.hpp"

std::string getProgram(const char *input) {

  std::fstream file(input, std::ios::in);

  try {
    if (file.is_open()) {
      std::string contents;
      file >> contents;
      return contents;
    }
  } catch (const std::ifstream::failure &e) {
    std::cerr << "Error reading file: " << e.what() << std::endl;
  }
  return "Error";
}

std::string getNextOfPattern() {
  return "roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv";
}

int getTotalDistance(std::string &directions) {
  std::string pattern = getNextOfPattern();
  char current_char;
  char next_char;

  int toNext = 0;
  int currentPosition = 0;
  int runningDistance = 0;
  int toNextBackup = toNext;
  int currentBackup = toNext;
  int runningBackup = toNext;

  for (int i = 0; i < directions.length(); i++){
    if(toNext == -1){
      // std::cout << "Hit end, recharging... " << std::endl;
      pattern += getNextOfPattern();
      toNext = toNextBackup;
      currentPosition = currentBackup;
      runningDistance = runningBackup;
      i--;
    } else {
      toNextBackup = toNext;
      currentBackup = currentPosition;
      runningBackup = runningDistance;
    }

    try{
      current_char = pattern[currentPosition];
      next_char = directions[i];
      // std::cout << "Current Char: " << current_char << "\nnext char: " << next_char << std::endl;

      toNext = pattern.find_first_of(next_char, toNext+1);
      runningDistance += (toNext - currentPosition);
      currentPosition = toNext;

    } catch(const std::exception& e){}
  }

  if (runningDistance == -1) {
    runningDistance = runningBackup;
  }

  return runningDistance;
}

int getTotalMAXDistance(std::string &directions){
  std::string groupedInstructions = "";

  std::sort(directions.begin(), directions.end());

  // std::cout << directions << std::endl;
  
  std::string tempOrder = "rvbgyo";
  
  for (char letter : tempOrder){
    if(directions.contains(letter)){
      groupedInstructions += directions.substr(directions.find_first_of(letter), std::count(directions.begin(), directions.end(), letter));
    }

  }

  tempOrder.~basic_string();

  std::cout << "\n\n\n\nSorted: " << groupedInstructions << std::endl;

  return getTotalDistance(groupedInstructions);

}