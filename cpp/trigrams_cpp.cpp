#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <chrono>
#include <cctype>

// Normalize word: lowercase and remove punctuation from start/end
std::string normalize_word(const std::string& word) {
    if (word.empty()) {
        return "";
    }
    
    // Convert to lowercase
    std::string normalized = word;
    std::transform(normalized.begin(), normalized.end(), normalized.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    
    // Remove punctuation from start
    size_t start = 0;
    while (start < normalized.length() && std::ispunct(normalized[start])) {
        start++;
    }
    
    // Remove punctuation from end
    size_t end = normalized.length();
    while (end > start && std::ispunct(normalized[end - 1])) {
        end--;
    }
    
    if (start >= end) {
        return ""; // Word was only punctuation
    }
    
    return normalized.substr(start, end - start);
}

int main(int argc, char* argv[]) {
    // Check command line arguments
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>" << std::endl;
        return 1;
    }
    
    std::string filename = argv[1];
    
    // Start timing
    auto start_time = std::chrono::high_resolution_clock::now();
    
    // Read file
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return 1;
    }
    
    // Read all words
    std::vector<std::string> words;
    std::string word;
    while (file >> word) {
        std::string normalized = normalize_word(word);
        if (!normalized.empty()) {
            words.push_back(normalized);
        }
    }
    file.close();
    
    // Check if we have enough words
    if (words.size() < 3) {
        std::cerr << "Error: File contains less than 3 words after normalization" << std::endl;
        return 1;
    }
    
    // Count trigrams
    std::unordered_map<std::string, long long> trigram_counts;
    for (size_t i = 0; i <= words.size() - 3; i++) {
        std::string trigram = words[i] + " " + words[i+1] + " " + words[i+2];
        trigram_counts[trigram]++;
    }
    
    // Convert to vector for sorting
    std::vector<std::pair<std::string, long long>> trigram_vec;
    for (const auto& pair : trigram_counts) {
        trigram_vec.push_back(pair);
    }
    
    // Sort: first by frequency (descending), then lexicographically by string
    std::sort(trigram_vec.begin(), trigram_vec.end(),
              [](const std::pair<std::string, long long>& a,
                 const std::pair<std::string, long long>& b) {
                  if (a.second != b.second) {
                      return a.second > b.second; // Higher frequency first
                  }
                  return a.first < b.first; // Lexicographic order
              });
    
    // End timing
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - start_time);
    auto duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    
    // Print top 5 trigrams
    std::cout << "Top 5 3-word sequences:" << std::endl;
    size_t top_count = std::min(static_cast<size_t>(5), trigram_vec.size());
    for (size_t i = 0; i < top_count; i++) {
        std::cout << (i + 1) << ". \"" << trigram_vec[i].first 
                  << "\" - " << trigram_vec[i].second << " times" << std::endl;
    }
    
    // Print execution time
    std::cout << std::endl << "Execution time: " << duration.count() 
              << " nanoseconds (" << duration_ms.count() << " ms)" << std::endl;
    
    return 0;
}


