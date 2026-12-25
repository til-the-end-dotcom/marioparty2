#!/bin/bash

# Debian and derivatives (apt)
if cat /etc/os-release | grep -E 'ID=debian|ID_LIKE=(.*)debian' &> /dev/null; then
    supported=true

    echo "Installing packages for Debian or derivative (apt)"

    sudo apt install python3-venv
    # Add i386 arch for wine32
    sudo apt -y install python3-pip
    sudo apt-get install -y gcc-mips-linux-gnu
    # Check if requirements.txt exists
    if [ ! -f "requirements.txt" ]; then
    echo "requirements.txt not found!"
    exit 1
    fi

    # Create a virtual environment in the 'venv' directory
    echo "Creating virtual environment..."
    python3 -m venv venv

    # Activate the virtual environment
    echo "Activating virtual environment..."
    source venv/bin/activate

    # Install the required dependencies
    echo "Installing dependencies..."
    pip install -r requirements.txt

    # IDO 5.3 for the libraries that were not built with GCC (see the Makefile)
    if [ ! -x tools/ido_recomp/linux/5.3/cc ]; then
        echo "Downloading IDO 5.3..."
        mkdir -p tools/ido_recomp/linux/5.3
        curl -fsSL https://github.com/decompals/ido-static-recomp/releases/latest/download/ido-5.3-recomp-linux.tar.gz | tar xz -C tools/ido_recomp/linux/5.3
    fi

    echo "Setup complete! Virtual environment is ready and dependencies are installed."

    # Keep the virtual environment activated (optional)
    exec "$SHELL"
fi