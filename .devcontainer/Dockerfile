FROM mcr.microsoft.com/devcontainers/cpp:ubuntu-22.04

# Install additional C++ development tools
RUN apt-get update && export DEBIAN_FRONTEND=noninteractive \
    && apt-get -y install --no-install-recommends \
    # Compilers and build tools
    clang-15 \
    clang-tools-15 \
    clang-tidy-15 \
    clang-format-15 \
    lldb-15 \
    lld-15 \
    libc++-15-dev \
    libc++abi-15-dev \
    # Static analysis tools
    cppcheck \
    iwyu \
    # Sanitizer libraries
    libasan6 \
    libubsan1 \
    libtsan0 \
    liblsan0 \
    # Performance tools
    valgrind \
    gdb \
    # Additional utilities
    ccache \
    ninja-build \
    doxygen \
    graphviz \
    # Benchmarking
    google-perftools \
    libgoogle-perftools-dev \
    && apt-get autoremove -y \
    && apt-get clean -y \
    && rm -rf /var/lib/apt/lists/*

# Set up clang alternatives to use version 15
RUN update-alternatives --install /usr/bin/clang clang /usr/bin/clang-15 100 \
    && update-alternatives --install /usr/bin/clang++ clang++ /usr/bin/clang++-15 100 \
    && update-alternatives --install /usr/bin/clang-tidy clang-tidy /usr/bin/clang-tidy-15 100 \
    && update-alternatives --install /usr/bin/clang-format clang-format /usr/bin/clang-format-15 100

# Set default compiler to clang
ENV CC=clang
ENV CXX=clang++

# Enable compiler cache
ENV PATH="/usr/lib/ccache:${PATH}"
