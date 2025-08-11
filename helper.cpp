#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <ctime>
#include <cstdlib>

#define FILES_PER_BATCH 10
#define OUTPUT_DIR "./output"


int random_between(int min, int max) {
    return rand() % (max - min + 1) + min;
}

std::string current_timestamp_yyyymmdd_hhmm() {
    time_t now = time(NULL);
    struct tm *t = gmtime(&now);  // Use UTC
    char buf[20];
    strftime(buf, sizeof(buf), "%Y%m%d.%H%M", t);  // "20250805.1430"
    return std::string(buf);
}

std::string generate_fake_uuid() {
    const char hex_chars[] = "0123456789abcdef";
    std::ostringstream oss;
    for (int i = 0; i < 36; ++i) {
        if (i == 8 || i == 13 || i == 18 || i == 23)
            oss << "-";
        else
            oss << hex_chars[rand() % 16];
    }
    return oss.str();
}

// Minimal placeholder for file content
std::string generate_fake_xml(const std::string& service, const std::string& uuid,
                              const std::string& start, const std::string& end) {
    std::ostringstream oss;
    oss << "<measDataFile>\n"
        << "  <fileHeader>\n"
        << "    <fileSender id=\"" << service << "\"/>\n"
        << "    <fileFormatVersion>1.0</fileFormatVersion>\n"
        << "  </fileHeader>\n"
        << "  <measData>\n"
        << "    <measInfo>\n"
        << "      <jobId>" << uuid << "</jobId>\n"
        << "      <startTime>" << start << "</startTime>\n"
        << "      <endTime>" << end << "</endTime>\n"
        << "    </measInfo>\n"
        << "  </measData>\n"
        << "</measDataFile>\n";
    return oss.str();
}

std::string current_timestamp_plus_minutes(int minutes) {
    time_t now = time(NULL) + (minutes * 60);
    struct tm *t = gmtime(&now);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y%m%d.%H%M", t);  // e.g., 20250805.1445
    return std::string(buf);
}


int main() {
    srand(time(NULL)); // Seed randomness

    std::vector<std::string> service_names = {"gNB001", "gNB002", "gNB003"};

    for (int i = 0; i < FILES_PER_BATCH; ++i) {
        std::string service = service_names[random_between(0, service_names.size() - 1)];
        std::string job_id = generate_fake_uuid();
        std::string rc_id = generate_fake_uuid();

        // Randomly decide type: A or D
        char file_type = (random_between(0, 1) == 0) ? 'A' : 'D';

        std::string start_ts = current_timestamp_yyyymmdd_hhmm();
        std::string end_ts = current_timestamp_plus_minutes(random_between(10, 90));  // 10–90 min later

        std::string start_date = start_ts.substr(0, 8); // 20250805
        std::string start_time = start_ts.substr(9, 4); // 1430
        std::string end_date = end_ts.substr(0, 8);     // maybe same or next day
        std::string end_time = end_ts.substr(9, 4);     // 1530

        std::string tz = "+0700";

        std::string filename;

        if (file_type == 'A') {
            filename = OUTPUT_DIR + "/" + file_type + start_date + "." + start_time + tz
                     + "-" + end_time + tz;
        } else { // Type D (or C)
            filename = OUTPUT_DIR + "/" + file_type + start_date + "." + start_time + tz
                     + "-" + end_date + "." + end_time + tz;
        }

        filename += "_-" + job_id
                  + "_" + service
                  + "_-_" + "RC" + rc_id
                  + ".xml";

        std::ofstream file(filename.c_str());
        if (!file.is_open()) {
            std::cerr << "Failed to create file: " << filename << "\n";
            continue;
        }

        std::string content = generate_fake_xml(service, job_id, start_ts, end_ts);
        file << content;
        file.close();

        std::cout << "Created [" << file_type << "]: " << filename << "\n";
    }

    return 0;
}
