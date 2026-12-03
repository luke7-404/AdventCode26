#include "Day1.hpp"

std::vector<int> txt_to_int_array(const char *input){

  std::fstream file(input, std::ios::in);
  std::vector<int> numbers;
  
  try{
    if(file.is_open()){
      int n;
      while (file >> n) {
        // std::cout << "Read number: " << n << std::endl; // Debugging output
        numbers.push_back(n);
      }
    }
  } catch (const std::ifstream::failure &e) {
    std::cerr << "Error reading file: " << e.what() << std::endl;
  }
  return numbers;
}

int indexOf(std::vector<int> &arr, int value) {
  auto it = std::find(arr.begin(), arr.end(), value);
  if (it != arr.end()) {
    return it - arr.begin(); // Return the index of the found value
  } else return 0; // Value not found
}

int indexOf(const std::vector<int> &arr, int value, int startIndex) {
  auto it = std::find(arr.begin() + startIndex, arr.end(), value);
  if (it != arr.end()) {
    return it - arr.begin(); // Return the index of the found value
  } else return 0; // Value not found
}

std::vector<std::vector<int>> filters(std::vector<int> &arr) {
  std::vector<std::vector<int>> result;
  std::vector<int> unique_numbers = arr; // Create a copy of the original array
  // Sort the array to prepare for unique operation
  std::sort(unique_numbers.begin(), unique_numbers.end());

  // find unique elements and resize the vector
  std::vector<int>::iterator it;
  it = std::unique(unique_numbers.begin(), unique_numbers.end());
  unique_numbers.resize(std::distance(unique_numbers.begin(), it));

  // count the number of unique elements
  std::vector<int> counts;
  for (int i = 0; i < unique_numbers.size(); i++)
  {
    counts.push_back(std::count(arr.begin(), arr.end(), unique_numbers[i]));
  }
  result.push_back(unique_numbers);
  result.push_back(counts);
  return result;
}

int find_MAX_ID(std::vector<int> &arr){

  auto filter_result = filters(arr);
  std::vector<int> &unique_numbers = filter_result[0];
  std::vector<int> &counts = filter_result[1];

  // std::for_each(counts.begin(), counts.end(), [](int count) {
  //   std::cout << "Count: " << count << std::endl; // Debugging output
  // });
  auto temp= counts;
  std::sort(temp.begin(), temp.end(), std::greater<int>());
  int index1 = indexOf(counts, temp[0]);
  int index2 = indexOf(counts, temp[1]);
  int index3 = indexOf(counts, temp[2], index2+1);
  // std::cout << index1 << " " << index2 << " " << index3 << std::endl; // Debugging output
  return unique_numbers[index1] * unique_numbers[index2] * unique_numbers[index3];
}

int find_MIN_ID(std::vector<int> &arr){

  auto filter_result = filters(arr);
  std::vector<int> &unique_numbers = filter_result[0];
  std::vector<int> &counts = filter_result[1];

  // std::for_each(counts.begin(), counts.end(), [](int count) {
  //   std::cout << "Count: " << count << std::endl; // Debugging output
  // });
  auto temp= counts;
  std::sort(temp.begin(), temp.end(), std::less<int>());
  
  int index1 = indexOf(counts, temp[0]);
  int index2 = indexOf(counts, temp[1], index1+1);
  int index3 = indexOf(counts, temp[2]);
  // std::cout << index1 << " " << index2 << " " << index3 << std::endl; // Debugging output
  return unique_numbers[index1] * unique_numbers[index2] * unique_numbers[index3];
}