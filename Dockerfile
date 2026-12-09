# Pull base image.
FROM ubuntu:24.04

COPY . /opt/conduit/

SHELL ["/bin/bash", "-c"]

# Define default working directory.
WORKDIR /opt/conduit

# Prevent interactive time zone config.
# adapted from https://askubuntu.com/a/1013396
ENV DEBIAN_FRONTEND=noninteractive

RUN \
  echo 'Acquire::http::Timeout "60";' >> "/etc/apt/apt.conf.d/99timeout" \
    && \
  echo 'Acquire::ftp::Timeout "60";' >> "/etc/apt/apt.conf.d/99timeout" \
    && \
  echo 'Acquire::Retries "100";' >> "/etc/apt/apt.conf.d/99timeout" \
    && \
  echo "buffed apt-get resiliency"

RUN \
  apt-get update -qq \
    && \
  apt-get install -y --no-install-recommends \
    build-essential \
    ca-certificates \
    clang \
    cmake \
    curl \
    doxygen \
    gdb \
    git \
    gzip \
    libbenchmark-dev \
    libcurl4-openssl-dev \
    libmetis-dev \
    libmpich-dev \
    libopenmpi-dev \
    locales \
    mpich \
    ninja-build \
    nodejs \
    npm \
    openmpi-bin \
    python3 \
    python3-dev \
    python3-pip \
    python3-venv \
    rename \
    tar \
    xz-utils \
    zlib1g-dev \
    && \
  apt-get clean \
    && \
  rm -rf /var/lib/apt/lists/* \
    && \
  echo "installed apt packages"

# adapted from https://users.open-mpi.narkive.com/tEPxZF0B/ompi-users-how-to-get-rid-of-openmpi-warning-unable-to-find-any-relevant-network-interfaces
RUN \
  echo "btl_base_warn_component_unused = 0" >> /etc/openmpi/openmpi-mca-params.conf \
    && \
  echo "configured system-wide openmpi mca parameters"

# install Python packages into a virtual environment on PATH
# (system pip is externally managed on ubuntu 24.04)
ENV VIRTUAL_ENV=/opt/venv
ENV PATH="${VIRTUAL_ENV}/bin:${PATH}"
RUN \
  python3 -m venv "${VIRTUAL_ENV}" \
    && \
  python3 -m pip install --timeout 60 --retries 100 --upgrade pip \
    && \
  python3 -m pip install --timeout 60 --retries 100 -r /opt/conduit/third-party/requirements.txt \
    && \
  python3 -m pip install --timeout 60 --retries 100 -r /opt/conduit/docs/requirements.txt \
    && \
  python3 -m pip install --timeout 60 --retries 100 editorconfig-checker==2.3.54 \
    && \
  ln -s "${VIRTUAL_ENV}/bin/ec" "${VIRTUAL_ENV}/bin/editorconfig-checker" \
    && \
  echo "installed Python packages"

RUN \
  npm install -g jsonlint@1.6.3 \
    && \
  echo "installed npm dependencies"

RUN \
  ./third-party/install_benchmark.sh \
    && \
  ./third-party/install_catch2.sh \
    && \
  echo "installed third party dependencies"

# set up locale
# adapted from https://stackoverflow.com/a/55077451
RUN \
  locale-gen en_US.UTF-8 \
    && \
  echo "generated en_US.UTF-8 locale"

ENV LC_ALL=C.UTF-8
ENV LANG=C.UTF-8

RUN \
  git remote set-url origin https://github.com/mmore500/conduit.git || true \
    && \
  echo "switched to https origin remote url"

# set up unprivileged user with access to /opt/conduit
# ubuntu 24.04 images ship a default "ubuntu" user at uid 1000
RUN \
  useradd --create-home --shell /bin/bash user \
    && \
  chgrp --recursive user /opt/conduit \
    && \
  chmod --recursive g+rwx /opt/conduit \
    && \
  echo "user granted permissions to /opt/conduit"

USER user

CMD ["bash"]
