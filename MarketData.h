#ifndef MARKETDATA_H
#define MARKETDATA_H

#include <string>
#include <iostream>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class MarketData {
    static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
        ((std::string*)userp)->append((char*)contents, size * nmemb);
        return size * nmemb;
    }

public:
    static double getPrice(const std::string& symbol, const std::string& apiKey) {
        CURL* curl;
        CURLcode res;
        std::string readBuffer;
        double price = 0.0;

        curl = curl_easy_init();
        if(curl) {
            // --- CHANGE 1: Finnhub URL ---
            // Endpoint: /quote
            std::string url = "https://finnhub.io/api/v1/quote?symbol="
                              + symbol + "&token=" + apiKey;

            curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);

            res = curl_easy_perform(curl);
            curl_easy_cleanup(curl);

            if(res == CURLE_OK) {
                // std::cout << "[DEBUG] Raw JSON: " << readBuffer << "\n"; // Uncomment if needed
                try {
                    auto jsonData = json::parse(readBuffer);

                    // --- CHANGE 2: Finnhub JSON Format ---
                    // Finnhub returns: {"c": 261.5, "d": 1.5, "dp": 0.6, ...}
                    // "c" stands for "Current Price"
                    if (jsonData.contains("c")) {
                        // Finnhub sends numbers directly (not strings), so no std::stod needed!
                        price = jsonData["c"];
                    } else {
                        std::cout << "Error: Could not find 'c' (price) in JSON.\n";
                    }
                } catch(...) {
                    std::cout << "CRASH: JSON Parsing failed.\n";
                }
            }
        }
        return price;
    }
};

#endif