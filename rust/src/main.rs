use std::collections::HashMap;
use std::env;
use std::fs::File;
use std::io::{BufRead, BufReader};
use std::time::Instant;

/// Normalize word: convert to lowercase and remove punctuation from start/end
fn normalize_word(w: &str) -> String {
    if w.is_empty() {
        return String::new();
    }
    
    // Convert to lowercase
    let lower = w.to_ascii_lowercase();
    
    // Remove punctuation from start and end
    let trimmed = lower.trim_start_matches(|c: char| c.is_ascii_punctuation())
                       .trim_end_matches(|c: char| c.is_ascii_punctuation());
    
    if trimmed.is_empty() {
        return String::new(); // Word was only punctuation
    }
    
    trimmed.to_string()
}

fn main() {
    // Check command line arguments
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <input_file>", args[0]);
        std::process::exit(1);
    }
    
    let filename = &args[1];
    
    // Start timing
    let start_time = Instant::now();
    
    // Read file
    let file = match File::open(filename) {
        Ok(f) => f,
        Err(e) => {
            eprintln!("Error: Could not open file {}: {}", filename, e);
            std::process::exit(1);
        }
    };
    
    // Read all words
    let mut words = Vec::new();
    let reader = BufReader::new(file);
    
    for line in reader.lines() {
        let line = match line {
            Ok(l) => l,
            Err(e) => {
                eprintln!("Error reading file: {}", e);
                std::process::exit(1);
            }
        };
        
        for word in line.split_whitespace() {
            let normalized = normalize_word(word);
            if !normalized.is_empty() {
                words.push(normalized);
            }
        }
    }
    
    // Check if we have enough words
    if words.len() < 3 {
        eprintln!("Error: File contains less than 3 words after normalization");
        std::process::exit(1);
    }
    
    // Count trigrams
    let mut freq: HashMap<String, u64> = HashMap::new();
    for i in 0..=(words.len() - 3) {
        let key = format!("{} {} {}", words[i], words[i + 1], words[i + 2]);
        *freq.entry(key).or_insert(0) += 1;
    }
    
    // Convert to vector for sorting
    let mut trigram_vec: Vec<(String, u64)> = freq.into_iter().collect();
    
    // Sort: first by frequency (descending), then lexicographically by string
    trigram_vec.sort_by(|a, b| {
        match b.1.cmp(&a.1) {
            std::cmp::Ordering::Equal => a.0.cmp(&b.0),
            other => other,
        }
    });
    
    // End timing
    let duration = start_time.elapsed();
    
    // Print top 5 trigrams
    println!("Top 5 3-word sequences:");
    let top_count = std::cmp::min(5, trigram_vec.len());
    for (i, (trigram, count)) in trigram_vec.iter().take(top_count).enumerate() {
        println!("{}. \"{}\" - {} times", i + 1, trigram, count);
    }
    
    // Print execution time
    println!("\nExecution time: {:.2} ms ({:?})", 
             duration.as_secs_f64() * 1000.0, duration);
    
    std::process::exit(0);
}

