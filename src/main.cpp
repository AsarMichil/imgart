#include "imgart/image.h"
#include "imgart/filters.h"
#include "imgart/pipeline.h"
#include <iostream>
#include <string>
#include <vector>

void print_usage() {
    std::cerr << "Usage: imgart <input> -o <output> [filters...]\n"
              << "\nFilters:\n"
              << "  --grayscale          Convert to grayscale\n"
              << "  --blur <radius>      Box blur with given radius\n"
              << "  --edge               Sobel edge detection\n"
              << "  --quantize <colors>  Reduce to N colors (median cut)\n"
              << "\nFlags:\n"
              << "  -v, --verbose        Print timing for each stage\n";
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        print_usage();
        return 1;
    }

    std::vector<std::string> args(argv + 1, argv + argc);

    std::string input_path;
    std::string output_path;
    bool verbose = false;

    imgart::Pipeline pipeline;

    for (size_t i = 0; i < args.size(); ++i) {
        const auto& arg = args[i];

        if (i == 0 && arg[0] != '-') {
            input_path = arg;
        } else if (arg == "-o" && i + 1 < args.size()) {
            output_path = args[++i];
        } else if (arg == "-v" || arg == "--verbose") {
            verbose = true;
        } else if (arg == "--grayscale") {
            pipeline.add("grayscale", imgart::make_grayscale());
        } else if (arg == "--blur" && i + 1 < args.size()) {
            int radius = std::stoi(args[++i]);
            pipeline.add("blur(r=" + std::to_string(radius) + ")", imgart::make_blur(radius));
        } else if (arg == "--edge") {
            pipeline.add("edge_detect", imgart::make_edge_detect());
        } else if (arg == "--quantize" && i + 1 < args.size()) {
            int colors = std::stoi(args[++i]);
            pipeline.add("quantize(n=" + std::to_string(colors) + ")", imgart::make_quantize(colors));
        } else {
            std::cerr << "Unknown argument: " << arg << "\n";
            print_usage();
            return 1;
        }
    }

    if (input_path.empty() || output_path.empty()) {
        std::cerr << "Error: input and output paths required\n";
        print_usage();
        return 1;
    }

    if (pipeline.size() == 0) {
        std::cerr << "Error: no filters specified\n";
        print_usage();
        return 1;
    }

    try {
        if (verbose) std::cout << "Loading: " << input_path << "\n";
        auto image = imgart::Image::load(input_path);
        if (verbose) std::cout << "  " << image.width() << "x" << image.height() << " pixels\n";

        if (verbose) std::cout << "Processing:\n";
        auto result = pipeline.execute(image, verbose);

        if (verbose) std::cout << "Saving: " << output_path << "\n";
        result.save(output_path);

        std::cout << "Done.\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}