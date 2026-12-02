#!/bin/bash

set -e

echo "Gravy 8 - Installing dependencies..."

detect_os() {
    if [[ "$OSTYPE" == "linux-gnu"* ]]; then
        if [ -f /etc/os-release ]; then
            . /etc/os-release
            OS=$ID
        else
            OS="linux"
        fi
    elif [[ "$OSTYPE" == "darwin"* ]]; then
        OS="macos"
    elif [[ "$OSTYPE" == "msys" || "$OSTYPE" == "cygwin" ]]; then
        OS="windows"
    else
        OS="unknown"
    fi
    echo "Detected OS: $OS"
}

install_raylib_linux() {
    case $1 in
        ubuntu|debian|pop|mint|elementary)
            echo "Installing raylib on Debian/Ubuntu..."
            sudo apt update
            sudo apt install -y build-essential libraylib-dev
            ;;
        fedora|rhel|centos|rocky|almalinux)
            echo "Installing raylib on Fedora/RHEL..."
            sudo dnf install -y gcc-c++ make raylib-devel
            ;;
        arch|manjaro|endeavouros)
            echo "Installing raylib on Arch..."
            sudo pacman -S --needed base-devel raylib
            ;;
        opensuse*)
            echo "Installing raylib on openSUSE..."
            sudo zypper install -y gcc-c++ make raylib-devel
            ;;
        *)
            echo "Unknown Linux distro. Trying to install via package manager..."
            if command -v apt &> /dev/null; then
                sudo apt update && sudo apt install -y build-essential libraylib-dev
            elif command -v dnf &> /dev/null; then
                sudo dnf install -y gcc-c++ make raylib-devel
            elif command -v pacman &> /dev/null; then
                sudo pacman -S --needed base-devel raylib
            elif command -v zypper &> /dev/null; then
                sudo zypper install -y gcc-c++ make raylib-devel
            else
                echo "Could not detect package manager. Please install raylib manually."
                exit 1
            fi
            ;;
    esac
}

install_raylib_macos() {
    if command -v brew &> /dev/null; then
        echo "Installing raylib via Homebrew..."
        brew install raylib
    else
        echo "Homebrew not found. Installing Homebrew first..."
        /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
        brew install raylib
    fi
}

install_raylib_windows() {
    echo "On Windows, you have a few options:"
    echo "1. Use MSYS2: pacman -S mingw-w64-x86_64-raylib"
    echo "2. Use vcpkg: vcpkg install raylib"
    echo "3. Download prebuilt from https://github.com/raysan5/raylib/releases"
    echo ""
    echo "After installing raylib, you may need to adjust LDFLAGS in the Makefile."
}

build_raylib_from_source() {
    echo "Building raylib from source..."
    cd /tmp
    git clone --depth 1 --branch 5.0 https://github.com/raysan5/raylib.git
    cd raylib/src
    make PLATFORM=PLATFORM_DESKTOP
    sudo make install PLATFORM=PLATFORM_DESKTOP
    cd /tmp
    rm -rf raylib
}

main() {
    detect_os

    case $OS in
        linux)
            install_raylib_linux "$OS"
            ;;
        macos)
            install_raylib_macos
            ;;
        windows)
            install_raylib_windows
            ;;
        *)
            echo "Unsupported OS. Attempting to build raylib from source..."
            build_raylib_from_source
            ;;
    esac

    echo ""
    echo "Dependencies installed. Building Gravy 8..."
    make

    echo ""
    echo "Build complete! Run with:"
    echo "  ./bin/gravy8 <rom_file> [fps]"
    echo ""
    echo "Or install system-wide with: sudo make install"
}

main "$@"