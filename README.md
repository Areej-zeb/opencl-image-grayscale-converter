# ISIC 2020 – OpenCL Grayscale Converter

A high-performance image processing application that converts JPEG images to grayscale using **OpenCL** for parallel GPU/CPU acceleration. Built in pure C, this project demonstrates efficient batch processing of the ISIC 2020 dermatology dataset.

[![Language](https://img.shields.io/badge/language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![OpenCL](https://img.shields.io/badge/OpenCL-1.2+-orange.svg)](https://www.khronos.org/opencl/)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)

## 🚀 Features

- **Parallel Processing**: Leverages OpenCL for GPU/CPU parallel computation
- **Batch Processing**: Handles entire directories of images automatically
- **Single Image Mode**: Convert individual images on demand
- **Optimized Performance**: Efficient memory management and kernel execution
- **Standards-Based**: Uses luminance formula (0.299R + 0.587G + 0.114B)
- **Cross-Platform**: Works on Linux, WSL2, and systems with OpenCL support

## 📋 Requirements

### System Requirements
- **OS**: Ubuntu 22.04+ (or WSL2 on Windows)
- **OpenCL**: Version 1.2 or higher
- **Compiler**: GCC with C11 support

### Dependencies
```bash
# Install required packages (Ubuntu/Debian)
sudo apt update
sudo apt install build-essential ocl-icd-opencl-dev clinfo make
```

### Verify OpenCL Installation
```bash
clinfo | grep -i "Device"
```

## 🏗️ Project Structure

```
.
├── src/                      # Source code files
│   ├── main.c               # Entry point and argument parsing
│   ├── opencl_utils.c       # OpenCL initialization and management
│   ├── opencl_utils.h
│   ├── processor.c          # Image processing logic
│   ├── processor.h
│   ├── image_io.c           # Image reading/writing (stb_image)
│   ├── image_io.h
│   ├── directory_scanner.c  # Directory traversal utilities
│   ├── directory_scanner.h
│   ├── stb_image.h          # Header-only image loader
│   └── stb_image_write.h    # Header-only image writer
├── kernels/                  # OpenCL kernel files
│   └── grayscale.cl         # RGB to grayscale kernel
├── build/                    # Compiled binaries (generated)
├── data/                     # Input images
│   └── ISIC_2020_Test_Input/
├── output/                   # Generated grayscale images
├── docs/                     # Documentation
│   ├── requirements.txt     # Detailed requirements
│   └── notes.txt
├── Makefile                  # Build configuration
└── README.md                 # This file
```

## 🔧 Installation

### 1. Clone the Repository
```bash
git clone https://github.com/Areej-zeb/opencl-image-grayscale-converter.git
cd opencl-image-grayscale-converter
```

### 2. Build the Project
```bash
make clean
make all
```

This will compile the source code and create the executable at `build/grayscale_converter`.

## 🎯 Usage

### Convert a Single Image
```bash
./build/grayscale_converter input.jpg output.jpg
```

### Convert an Entire Directory
```bash
./build/grayscale_converter data/ISIC_2020_Test_Input output/
```

The program will automatically:
- Scan the input directory for all `.jpg` files
- Process each image in parallel using OpenCL
- Save grayscale versions to the output directory
- Preserve original filenames with grayscale content

### Command-Line Arguments
```
Usage:
  ./build/grayscale_converter <input_image.jpg> <output_image.jpg>
  ./build/grayscale_converter <input_directory> <output_directory>
```

## 🧪 How It Works

### Grayscale Conversion Algorithm
The application uses the **ITU-R BT.601** luminance formula:

```
Gray = 0.299 × R + 0.587 × G + 0.114 × B
```

This formula accounts for human eye sensitivity to different colors.

### OpenCL Kernel
The `rgb_to_gray` kernel processes each pixel independently:
1. Reads RGB values (3 channels per pixel)
2. Applies luminance formula
3. Clamps result to valid range [0, 255]
4. Writes grayscale value to output buffer

### Parallel Execution
- **Global Work Size**: width × height (one work-item per pixel)
- **Memory**: Efficient buffer management with CL_MEM_READ_ONLY and CL_MEM_WRITE_ONLY flags
- **Synchronization**: Command queue ensures proper execution order

## 📊 Performance

The parallel nature of OpenCL provides significant speedup compared to sequential CPU processing:
- Processes thousands of pixels simultaneously
- Scales with available compute units
- Efficient for large datasets like ISIC 2020

## 🛠️ Development

### Compilation Flags
- `-O2`: Optimization level 2
- `-Wall -Wextra`: Enable all warnings
- `-std=c11`: Use C11 standard

### Clean Build
```bash
make clean    # Remove object files and binaries
make all      # Rebuild from scratch
```

### Adding New Features
1. Kernel modifications: Edit `kernels/grayscale.cl`
2. Application logic: Modify files in `src/`
3. Rebuild: Run `make all`

## 🐛 Troubleshooting

### OpenCL Errors
```bash
# Check OpenCL platforms and devices
clinfo

# Verify kernel compilation
# Check console output for kernel build errors
```

### Common Issues
- **"No OpenCL platforms found"**: Install OpenCL runtime/drivers
- **"Kernel build failed"**: Check `kernels/grayscale.cl` syntax
- **"Failed to load image"**: Ensure input is valid JPEG format

## 📝 Notes

- Uses `stb_image` and `stb_image_write` (header-only libraries)
- No external dependencies beyond OpenCL
- Supports JPEG input/output format
- Memory-efficient streaming for large images

## 🤝 Contributing

Contributions are welcome! Please feel free to submit issues or pull requests.

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🎓 Academic Context

This project was developed as part of a High Performance Computing course assignment, demonstrating practical application of:
- Parallel programming with OpenCL
- GPU/CPU compute optimization
- C programming and system-level operations
- Batch image processing workflows

## 📚 References

- [OpenCL Programming Guide](https://www.khronos.org/opencl/)
- [stb Libraries](https://github.com/nothings/stb)
- [ISIC 2020 Challenge](https://challenge2020.isic-archive.com/)
- [ITU-R BT.601 Standard](https://www.itu.int/rec/R-REC-BT.601)

## 👤 Author

Areej Zeb - [@Areej-zeb](https://github.com/Areej-zeb)

## 🙏 Acknowledgments

- ISIC Archive for providing the dermatology image dataset
- Sean Barrett for the stb image libraries
- Khronos Group for OpenCL specification
