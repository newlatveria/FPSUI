#pragma once

#include <string>
#include <atomic>

struct BrowserState {
    bool show_browser = false;
    std::string url_buffer = "https://www.google.com";
    std::string current_url;
    std::string page_content = "Browser ready. Enter a URL and press Load.";
    std::atomic<bool> is_loading{false};
    float window_width = 800.0f;
    float window_height = 600.0f;
};

class Browser {
public:
    static std::string sanitize_url(const std::string& url);
    static std::string fetch_url(const std::string& url);
    static std::string extract_readable_text(const std::string& html);
    static void load_url_async(BrowserState& state, const std::string& url);
};