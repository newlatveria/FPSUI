#include "Browser.h"
#include <thread>
#include <array>
#include <memory>
#include <cstdio>
#include <algorithm>
#include <cctype>
#include <regex>
#include <fstream>
#include <unistd.h>

std::string Browser::sanitize_url(const std::string& url) {
    // Basic URL validation and sanitization
    std::string sanitized = url;
    
    // Remove any whitespace
    sanitized.erase(std::remove_if(sanitized.begin(), sanitized.end(), ::isspace), sanitized.end());
    
    // Check if URL starts with http:// or https://
    if (sanitized.find("http://") != 0 && sanitized.find("https://") != 0) {
        // Add https:// prefix if missing
        sanitized = "https://" + sanitized;
    }
    
    // Basic validation: URL should only contain safe characters
    // Allow alphanumeric, dots, slashes, colons, hyphens, underscores, question marks, ampersands, equals, percent
    std::regex valid_url_regex(R"(^https?://[a-zA-Z0-9\-._~:/?#\[\]@!$&'()*+,;=%]+$)");
    
    if (!std::regex_match(sanitized, valid_url_regex)) {
        return ""; // Invalid URL
    }
    
    // Additional security: reject URLs with shell metacharacters
    const std::string dangerous_chars = ";&|`$()<>";
    for (char c : dangerous_chars) {
        if (sanitized.find(c) != std::string::npos) {
            return ""; // Contains dangerous character
        }
    }
    
    return sanitized;
}

std::string Browser::fetch_url(const std::string& url) {
    // URL has already been sanitized, but we'll use additional safety measures
    
    // Create a temporary file to store output
    char temp_file[] = "/tmp/browser_fetch_XXXXXX";
    int fd = mkstemp(temp_file);
    if (fd == -1) {
        return "Error: Could not create temporary file.";
    }
    close(fd);
    
    // Build command with proper escaping
    // Using -o to write to file instead of stdout for better control
    std::string command = "curl -s -L --max-time 10 --max-filesize 5242880 "  // 5MB max
                         "--user-agent 'HardwareMonitor/1.0' "
                         "-o '" + std::string(temp_file) + "' "
                         "'" + url + "' 2>/dev/null";
    
    // Execute curl
    int result = system(command.c_str());
    
    // Read the result
    std::string content;
    std::ifstream file(temp_file);
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            content += line + "\n";
        }
        file.close();
    }
    
    // Clean up temp file
    unlink(temp_file);
    
    if (result != 0 || content.empty()) {
        return "Error: Could not retrieve content. Check your internet connection or URL.";
    }
    
    return content;
}

std::string Browser::extract_readable_text(const std::string& html) {
    std::string result;
    bool in_tag = false;
    bool in_script = false;
    bool in_style = false;
    
    for (size_t i = 0; i < html.length(); i++) {
        if (html[i] == '<') {
            in_tag = true;
            if (i + 7 < html.length() && html.substr(i, 7) == "<script") {
                in_script = true;
            }
            if (i + 6 < html.length() && html.substr(i, 6) == "<style") {
                in_style = true;
            }
            if (i + 8 < html.length() && html.substr(i, 9) == "</script>") {
                in_script = false;
            }
            if (i + 7 < html.length() && html.substr(i, 8) == "</style>") {
                in_style = false;
            }
        } else if (html[i] == '>') {
            in_tag = false;
            continue;
        } else if (!in_tag && !in_script && !in_style) {
            result += html[i];
        }
    }
    
    // Clean up whitespace
    std::string cleaned;
    bool last_was_space = false;
    for (char c : result) {
        if (c == '\n' || c == '\r' || c == '\t') {
            c = ' ';
        }
        if (c == ' ') {
            if (!last_was_space) {
                cleaned += c;
            }
            last_was_space = true;
        } else {
            cleaned += c;
            last_was_space = false;
        }
    }
    
    // Trim leading/trailing whitespace
    size_t start = cleaned.find_first_not_of(" \t\n\r");
    size_t end = cleaned.find_last_not_of(" \t\n\r");
    if (start != std::string::npos && end != std::string::npos) {
        cleaned = cleaned.substr(start, end - start + 1);
    }
    
    return cleaned;
}

void Browser::load_url_async(BrowserState& state, const std::string& url) {
    // Sanitize URL first
    std::string sanitized_url = sanitize_url(url);
    
    if (sanitized_url.empty()) {
        state.page_content = "Error: Invalid or potentially unsafe URL. Please check the URL and try again.";
        state.is_loading = false;
        return;
    }
    
    state.is_loading = true;
    state.current_url = sanitized_url;
    
    std::thread([&state, sanitized_url]() {
        std::string html = fetch_url(sanitized_url);
        std::string readable = extract_readable_text(html);
        
        if (readable.length() > 10000) {
            readable = readable.substr(0, 10000) + "\n\n[Content truncated for display...]";
        }
        
        state.page_content = readable.empty() ? "Error: Could not retrieve readable content." : readable;
        state.is_loading = false;
    }).detach();
}