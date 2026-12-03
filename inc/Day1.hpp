#ifndef Day1_HPP
#define Day1_HPP

  #include <algorithm>
  #include <fstream>
  #include <vector>
  #include <iostream>


  std::vector<int> txt_to_int_array(const char *input);
  std::vector<std::vector<int>> filters(std::vector<int> &arr);
  int find_MAX_ID(std::vector<int> &arr);
  int find_MIN_ID(std::vector<int> &arr);

#endif // Day1_HPP