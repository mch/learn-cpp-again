FROM mcr.microsoft.com/devcontainers/cpp:ubuntu-24.04

ENV DEBIAN_FRONTEND=noninteractive

# Install additional C++ development tools
RUN apt-get update \
    && apt-get -y install --no-install-recommends \
    # Compilers and build tools
    clang-15 \
    clang-tools-15 \
    clang-tidy-15 \
    clang-format-15 \
    clangd \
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
    libgoogle-perftools-dev

# Set up clang alternatives to use version 15
RUN update-alternatives --install /usr/bin/clang clang /usr/bin/clang-15 100 \
    && update-alternatives --install /usr/bin/clang++ clang++ /usr/bin/clang++-15 100 \
    && update-alternatives --install /usr/bin/clang-tidy clang-tidy /usr/bin/clang-tidy-15 100 \
    && update-alternatives --install /usr/bin/clang-format clang-format /usr/bin/clang-format-15 100

# Install and configure mise
RUN apt-get -y install --no-install-recommends curl && \
    install -dm 755 /etc/apt/keyrings && \
    curl -fsSL https://mise.jdx.dev/gpg-key.pub | gpg --dearmor -o /etc/apt/keyrings/mise-archive-keyring.gpg 1> /dev/null && \
    ARCH=$(dpkg --print-architecture) && \
    echo "deb [signed-by=/etc/apt/keyrings/mise-archive-keyring.gpg arch=${ARCH}] https://mise.jdx.dev/deb stable main" | tee /etc/apt/sources.list.d/mise.list && \
    apt-get update -y && \
    apt-get install -y mise && \
    mise use -g watchexec@latest node@latest "npm:@devcontainers/cli@latest" && \
    mise x -- npm install -g npm

# APT clean up
RUN apt-get autoremove -y \
    && apt-get clean -y \
    && rm -rf /var/lib/apt/lists/*

# Set default compiler to clang
ENV CC=clang
ENV CXX=clang++

# Enable compiler cache
ENV PATH="/usr/lib/ccache:${PATH}"
