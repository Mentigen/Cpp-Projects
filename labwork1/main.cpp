#include <iostream>
#include <fstream>
#include <cstring>
#include <climits>
#include <ctime>

/////////////////////// Str to Int/LL /////////////////////////////////////////

int StrToInt(const char* str) { 
  int result = 0;
  for (int i = 0; str[i] != '\0'; i++) {
    if (str[i] >= '0' && str[i] <= '9') {
      result = result * 10 + (str[i] - '0');
    } else {
      break;
    }
  }
  return result;
}

bool MyStrtoll(const char* str, long long& result) { 
  result = 0;
  bool negative = false;

  while (*str == ' ') ++str;
  if (*str == '-') {
    negative = true;
    ++str;
  } else if (*str == '+') {
    ++str;
  }

  if (!std::isdigit(*str)) return false;
  while (std::isdigit(*str)) {
    int digit = *str - '0';
    if (result > (LLONG_MAX - digit) / 10) return false; 
    result = result * 10 + digit;
    ++str;
  }

  if (*str != '\0') return false;

  if (negative) result = -result;

  return true;
}

/////////////////////// Date Parser/Converter //////////////////////////////////

int ParseNumber(const char* str, int start, int length) {
    int num = 0;
    for (int i = start; i < (start + length); i++) {
        num = num * 10 + (str[i] - '0');
    }
    return num;
}
 
int ParseMonth(const char* str) {
    const char* month[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jum", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    for (int i = 0; i < 12; ++i) {
        if (str[0] == month[i][0] && str[1] == month[i][1] && str[2] == month[i][2]) {
            return i;
        }
    }
    return -1;
}
 
long long ConvertToSeconds (const char* dateTimeStr) {
 
    std::tm tm = {};
 
    tm.tm_mday = ParseNumber(dateTimeStr, 0, 2);
 
    const char* month[3] {&dateTimeStr[3], &dateTimeStr[4], &dateTimeStr[5]};
    tm.tm_mon = ParseMonth(*month);
 
    tm.tm_year = ParseNumber(dateTimeStr, 7, 4) - 1900;
 
    tm.tm_hour = ParseNumber(dateTimeStr, 12, 2);
    tm.tm_min = ParseNumber(dateTimeStr, 15, 2);
    tm.tm_sec = ParseNumber(dateTimeStr, 18, 2);
 
    time_t timeSinceEpoch = mktime(&tm);
    if (timeSinceEpoch == -1) {
        std::cout << "Time convert error";
    }
 
    char tzSign = dateTimeStr[21];
    int tzHours = ParseNumber(dateTimeStr, 22, 2);
    int tzMinutes = ParseNumber(dateTimeStr, 24, 2);
    int tzSeconds = (tzHours * 3600) + (tzMinutes * 60);
 
    if (tzSign == '-') {
        timeSinceEpoch += tzSeconds;
    } else {
        timeSinceEpoch -= tzSeconds;
    }
 
    return static_cast<long long>(timeSinceEpoch);
}
 
/////////////////////// Log Parser /////////////////////////////////////////////

struct LogFile {
  char local_time[30]; 
  int status;           
  char url[512];       
};

bool LogParse(const char* line, LogFile& log) {
  int total_i = 0, current_i = 0;

  while (line[total_i] != '[' && line[total_i] != '\0') {
    total_i++;
  }
  if (line[total_i] == '[') {
    total_i++;
  }

  current_i = 0;
  while (line[total_i] != ']' && line[total_i] != '\0') {
    log.local_time[current_i++] = line[total_i++];
  }
  log.local_time[current_i] = '\0';

  while (line[total_i] != '"' && line[total_i] != '\0') {
    total_i++;  
  }
  if (line[total_i] == '"') {
    total_i++; 
  }

  while (line[total_i] != ' ' && line[total_i] != '\0') {
    total_i++;
  }
  if (line[total_i] == ' ') {
    total_i++; 
  }

  current_i = 0;
  while (line[total_i] != ' ' && line[total_i] != '\0' && current_i < sizeof(log.url) - 1) {
    log.url[current_i++] = line[total_i++];
  }
  log.url[current_i] = '\0'; 

  int end_i = strlen(line) - 1;

  while (end_i >= 0 && line[end_i] == ' ') {
    end_i--;
  }

  while (end_i >= 0 && line[end_i] != ' ') {
    end_i--;
  }
  while (end_i >= 0 && line[end_i] == ' ') {
    end_i--;
  }

  char status_str[10];
  current_i = 0;
  while (end_i >= 0 && line[end_i] != ' ') {
    status_str[current_i++] = line[end_i--];
  }
  status_str[current_i] = '\0';

  std::swap(status_str[0] ,status_str[2]);

  log.status = StrToInt(status_str);

  return true;
}

void WriteOutput(std::ofstream* output_file, bool print_to_console, const char* message) {
  if (output_file != nullptr && output_file->is_open()) {
    *output_file << message;
  }
  if (print_to_console) {
    std::cout << message;
  }
}

///////////////////////// Window/Stats ///////////////////////////////////////////////

void FindMaxWindow(const char* filename, long long window_duration, long long from_timestamp, long long to_timestamp, std::ofstream* output_file, bool print_to_console) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cout << "File open error: " << filename << std::endl;
    return;
  }

  LogFile log;
  const int MaxLineLength = 512;
  char line[MaxLineLength];

  long long max_requests = 0;
  long long max_window_start = 0;

  const int BufferSize = 10000;
  long long time_buffer[BufferSize];
  int head = 0;
  int tail = 0;
  int current_count = 0;

  while (file.getline(line, MaxLineLength)) {
    if (LogParse(line, log)) {
      long long request_time = ConvertToSeconds(log.local_time);

      if (request_time < from_timestamp || request_time > to_timestamp) {
        continue;
      }

      while (current_count > 0 && request_time - time_buffer[head] >= window_duration) {
        head = (head + 1) % BufferSize;
        current_count--;
      }

      time_buffer[tail] = request_time;
      tail = (tail + 1) % BufferSize;
      current_count++;

      if (current_count > BufferSize) {
        std::cout << "Buffer overflow\n";
        std::exit(1);
      }

      if (current_count > max_requests) {
        max_requests = current_count;
        max_window_start = time_buffer[head];
      }
    }
  }

  file.close();

  if (max_requests > 0) {
    char message[100];
    std::sprintf(message, "Max requests: %lld at window starting: %lld\n", max_requests, max_window_start);
    WriteOutput(output_file, print_to_console, message);
  } else {
    WriteOutput(output_file, print_to_console, "No requests have found.\n");
  }
}

void ParseFromFile(const char* filename, long long from, long long to, std::ofstream* output_file, bool print_to_console, long long stats, long long window) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cout << "Error: could not open file " << filename << std::endl;
    return;
  }

  LogFile log;
  const int MaxLineLength = 512;
  char line[MaxLineLength];

  const int MaxUrls = 5000;
  const int MaxUrlLength = 256;
  struct UrlCount {
    char url[MaxUrlLength];
    int count;
  };
  UrlCount url_counts[MaxUrls];
  int url_counts_size = 0;

  bool process_error_logs = (output_file != nullptr);

  while (file.getline(line, MaxLineLength)) {
    if (LogParse(line, log)) {
      long long log_time = ConvertToSeconds(log.local_time);

      if (log_time >= from && log_time <= to) {
        if (log.status >= 500 && log.status < 600) {
          if (process_error_logs) {
            char message[512];
            std::sprintf(message, "%s - %s - Status: %d\n", log.local_time, log.url, log.status);
            WriteOutput(output_file, print_to_console, message);
          }

          int idx = -1;
          for (int i = 0; i < url_counts_size; ++i) {
            if (std::strncmp(url_counts[i].url, log.url, MaxUrlLength) == 0) {
              idx = i;
              break;
            }
          }
          if (idx != -1) {
            url_counts[idx].count++;
          } else {
            if (url_counts_size < MaxUrls) {
              std::strncpy(url_counts[url_counts_size].url, log.url, MaxUrlLength - 1);
              url_counts[url_counts_size].url[MaxUrlLength - 1] = '\0';
              url_counts[url_counts_size].count = 1;
              url_counts_size++;
            } else {
              std::cout << "Warning: URL counts array is full.\n";
            }
          }
        }
      }
    } else {
      std::cout << "Error parsing log line: " << line << std::endl;
    }
  }

  file.close();

  if (url_counts_size > 0 && stats > 0) {
    for (int i = 0; i < url_counts_size - 1; ++i) {
      int max_idx = i;
      for (int j = i + 1; j < url_counts_size; ++j) {
        if (url_counts[j].count > url_counts[max_idx].count) {
          max_idx = j;
        }
      }
      if (max_idx != i) {
        UrlCount temp = url_counts[i];
        url_counts[i] = url_counts[max_idx];
        url_counts[max_idx] = temp;
      }
    }

    int output_count = stats < url_counts_size ? stats : url_counts_size;

    char line[512];
    std::snprintf(line, sizeof(line), "Top %d most frequent 5XX requests:\n", output_count);
    WriteOutput(output_file, print_to_console, line);
    for (int i = 0; i < output_count; ++i) {
      std::snprintf(line, sizeof(line), "%d: %s (%d times)\n", i + 1,  url_counts[i].url, url_counts[i].count);
      WriteOutput(output_file, print_to_console, line);
    }
  }

  if (window > 0) {
    FindMaxWindow(filename, window, from, to, output_file,
                  print_to_console);
  }
}

//////////////////////////// CMD Parser ////////////////////////////////////////

void Parser(int argc, char** argv, long long& from, long long& to, std::ofstream*& output_file_ptr, bool& print, const char*& filename, long long& stats, long long& window) {
  const char* output = nullptr;
  bool file_specified = false; 

  for (int i = 1; i < argc; ++i) {
    if (std::strncmp(argv[i], "--output=", 9) == 0) {
      output = argv[i] + 9;
    } else if (std::strcmp(argv[i], "-o") == 0) {
      if (i + 1 < argc && argv[i + 1][0] != '-') {
        output = argv[++i];
      }
    } else if (std::strcmp(argv[i], "--print") == 0 || std::strcmp(argv[i], "-p") == 0) {
      print = true;
    } else if (std::strncmp(argv[i], "--stats=", 8) == 0) {
      const char* stats_str = argv[i] + 8;
      if (!MyStrtoll(stats_str, stats)) {
        stats = 10;
      }
    } else if (std::strcmp(argv[i], "-s") == 0) {
      if (i + 1 < argc && argv[i + 1][0] != '-') {
        const char* stats_str = argv[++i];
        if (!MyStrtoll(stats_str, stats)) {
          std::cout << "Error: invalid value for -s: " << stats_str << std::endl;
          stats = 10;
        }
      } else {
        stats = 10;
      }
    } else if (std::strncmp(argv[i], "--window=", 9) == 0) {
      const char* window_str = argv[i] + 9;
      if (!MyStrtoll(window_str, window)) {
        window = 0;
      }
    } else if (std::strcmp(argv[i], "-w") == 0) {
      if (i + 1 < argc && argv[i + 1][0] != '-') {
        const char* window_str = argv[++i];
        if (!MyStrtoll(window_str, window)) {
          std::cout << "Error: invalid value for -w: " << window_str << std::endl;
          window = 0;
        }
      } else {
        window = 0;
      }
    } else if (std::strncmp(argv[i], "--from=", 7) == 0) {
      const char* from_str = argv[i] + 7;
      if (!MyStrtoll(from_str, from)) {
        from = 0; 
      }
    } else if (std::strcmp(argv[i], "-f") == 0) {
      if (i + 1 < argc && argv[i + 1][0] != '-') {
        const char* from_str = argv[++i];
        if (!MyStrtoll(from_str, from)) {
          from = 0;
        }
      } else {
        from = 0;
      }
    } else if (std::strncmp(argv[i], "--to=", 5) == 0) {
      const char* to_str = argv[i] + 5;
      if (!MyStrtoll(to_str, to)) {
        to = LLONG_MAX;  
      }
    } else if (std::strcmp(argv[i], "-e") == 0) {
      if (i + 1 < argc && argv[i + 1][0] != '-') {
        const char* to_str = argv[++i];
        if (!MyStrtoll(to_str, to)) {
          to = LLONG_MAX;
        }
      } else {
        to = LLONG_MAX;
      }
    } else if (argv[i][0] != '-') {
      filename = argv[i];
      file_specified = true;
    } else {
      std::cout << "Unknown argument: " << argv[i] << "\n";
    }
  }

  if (!file_specified) {
    std::cout << "Error: log file not specified.\n";
    std::exit(1);
  }

  if (output) {
    static std::ofstream output_file;
    output_file.open(output);
    if (!output_file.is_open()) {
      std::cout << "Error: could not open output file " << output << std::endl;
      std::exit(1);
    }
    output_file_ptr = &output_file;
  }
}

int main(int argc, char** argv) {
  long long from_timestamp = 0;       
  long long to_timestamp = LLONG_MAX; 
  long long window = 0;                
  std::ofstream* output_file_ptr = nullptr;
  bool print_to_console = false;
  const char* filename = nullptr;
  long long stats = 10; 

  Parser(argc, argv, from_timestamp, to_timestamp, output_file_ptr, print_to_console, filename, stats, window);

  if (!filename) {
    std::cout << "Error: no log file specified." << std::endl;
    return 1;
  }

  ParseFromFile(filename, from_timestamp, to_timestamp, output_file_ptr, print_to_console, stats, window);

  if (output_file_ptr) {
    output_file_ptr->close();
  }

  return 0;
}