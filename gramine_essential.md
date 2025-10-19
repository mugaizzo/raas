# base image ubuntu 22.04

## install gramine:

```bash
sudo curl -fsSLo /etc/apt/keyrings/gramine-keyring-$(lsb_release -sc).gpg https://packages.gramineproject.io/gramine-keyring-$(lsb_release -sc).gpg
echo "deb [arch=amd64 signed-by=/etc/apt/keyrings/gramine-keyring-$(lsb_release -sc).gpg] https://packages.gramineproject.io/ $(lsb_release -sc) main" \ | sudo tee /etc/apt/sources.list.d/gramine.list



sudo curl -fsSLo /etc/apt/keyrings/intel-sgx-deb.asc https://download.01.org/intel-sgx/sgx_repo/ubuntu/intel-sgx-deb.key
echo "deb [arch=amd64 signed-by=/etc/apt/keyrings/intel-sgx-deb.asc] https://download.01.org/intel-sgx/sgx_repo/ubuntu $(lsb_release -sc) main" \ | sudo tee /etc/apt/sources.list.d/intel-sgx.list

sudo apt-get update
sudo apt-get install gramine
```

is-sgx-available
gramine-sgx-gen-private-key

## install gsc

### clone gsc

```bash
git clone https://github.com/gramineproject/gsc.git
```

### install additional libs

```bash
sudo apt-get install -y python3 python3-pip
pip3 install docker jinja2 tomli tomli-w pyyaml

```

## install docker from script

```bash
curl -fsSL https://get.docker.com | bash


sudo groupadd docker

sudo usermod -aG docker $USER

newgrp docker

docker run hello-world
```

## development workflow

add tun interface:

```bash
sudo ip tuntap add name ogstun mode tun
sudo ip addr add 10.45.0.1/16 dev ogstun
sudo ip addr add 2001:db8:cafe::1/48 dev ogstun
sudo ip link set ogstun up

```

Change Dockerfile then build

```bash
docker build  --no-cache -t open5gsapt .
```

build gramine base image:

```bash
(cd ~/gsc && ./gsc build-gramine graminebase -c config.yaml.graminebase)

```

gsc build command:

```bash
(cd ~/gsc/ && ./gsc build --insecure-args open5gsapt ~/gsc/test/generic.manifest -c ~/gsc/config.yaml.template)
```

sign image command:

```bash
(cd ~/gsc && ./gsc sign-image open5gsapt ~/.config/gramine/enclave-key.pem -c config.yaml.template)
```

docker run command:

```bash
docker run --rm --cap-add=NET_ADMIN --network=host --device=/dev/net/tun --device=/dev/sgx_enclave -v /var/run/aesmd/aesm.socket:/var/run/aesmd/aesm.socket -it --entrypoint /bin/bash gsc-open5gsapt
```

## helper files

### docker file

```Dockerfile
FROM ubuntu:22.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive

# Install updates and dependencies
RUN apt-get update && \
    apt-get install -y --no-install-recommends \
        python3-pip \
        python3-setuptools \
        python3-wheel \
        ninja-build \
        build-essential \
        flex \
        bison \
        git \
        cmake \
        libsctp-dev \
        libgnutls28-dev \
        libgcrypt-dev \
        libssl-dev \
        libidn11-dev \
        libmongoc-dev \
        libbson-dev \
        libyaml-dev \
        meson \
        curl \
        gnupg \
        ca-certificates \
        libmicrohttpd-dev \
        libcurl4-gnutls-dev \
        libnghttp2-dev \
        libtins-dev \
        libidn11-dev \
        libtalloc-dev \
        net-tools \
        iproute2



RUN curl -fsSL https://deb.nodesource.com/gpgkey/nodesource-repo.gpg.key | gpg --dearmor -o /etc/apt/keyrings/nodesource.gpg && \
 NODE_MAJOR=20 && \
    echo "deb [signed-by=/etc/apt/keyrings/nodesource.gpg] https://deb.nodesource.com/node_$NODE_MAJOR.x nodistro main" | tee /etc/apt/sources.list.d/nodesource.list && \
    apt-get update && apt install nodejs -y


RUN git clone --recursive https://github.com/open5gs/open5gs && cd open5gs && \
     meson build --prefix=`pwd`/install && \
    ninja -C build && cd build && ninja install && \
    mkdir -p /open5gs/install/include

ENTRYPOINT ["./entrypoint.sh"]
# CMD ["/bin/bash"]


```

entrypoint:

```bash
#!/bin/bash

#set -eo pipefail


# tun iface create
function tun_create {
    if ! grep "ogstun" /proc/net/dev > /dev/null; then
        echo "Creating ogstun device"
        ip tuntap add name ogstun mode tun
    fi

    ip addr del $IPV4_TUN_ADDR dev ogstun 2> /dev/null || true
    ip addr add $IPV4_TUN_ADDR dev ogstun;

    sysctl -w net.ipv6.conf.all.disable_ipv6=0;
    ip addr del $IPV6_TUN_ADDR dev ogstun 2> /dev/null || true
    ip addr add $IPV6_TUN_ADDR dev ogstun

    ip link set ogstun up
    sh -c "echo 1 > /proc/sys/net/ipv4/ip_forward";
    if [ "$ENABLE_NAT" = true ] ; then
      iptables -t nat -A POSTROUTING -s $IPV4_TUN_SUBNET ! -o ogstun -j MASQUERADE;
    fi
}

#tun_create

sleep infinity
```

### config.yaml

confi.yaml.graminebase: used for building gramine base image

```yaml
Distro: "ubuntu:22.04"

Registry: ""

Gramine:
  Repository: "https://github.com/gramineproject/gramine.git"
  Branch: "master"
```

config.yaml used for building packages

```yaml
Distro: "auto"

Registry: ""
Gramine:
  Image: "graminebase"
  Repository: "https://github.com/gramineproject/gramine.git"
  Branch: "master"
```


generic.manifest
```
sgx.enclave_size = "4G"
sgx.max_threads = 8
#sgx.trusted_files = [
#  "file:/gramine/app_files/entrypoint.manifest",  # unused entry, only to test merging of manifests
#]

libos.entrypoint = "/entrypoint.sh"

fs.mounts = [
  { path = "/entrypoint.sh", uri = "file:{{ .entrypoint_path }}" }, # GSC will replace .entrypoint_path with the actual path
  { path = "/bin/bash", uri = "file:/bin/bash" }, # entrypoint uses bash
  { path = "/usr/bin/ip", uri = "file:/usr/bin/ip" },
  { path = "/usr/bin/sysctl", uri = "file:/usr/bin/sysctl" },
  { path = "/usr/sbin/iptables", uri = "file:/usr/sbin/iptables" },
  { path = "/proc/net/dev", uri = "file:/proc/net/dev", type = "host_file" }, # Need to access host's /proc/net/dev
  { path = "/proc/sys/net/ipv4/ip_forward", uri = "file:/proc/sys/net/ipv4/ip_forward", type = "host_file" }, # For ip_forward
  { path = "/open5gs/install/bin/open5gs-upfd", uri = "file:/open5gs/install/bin/open5gs-upfd" },

]

sgx.allowed_files = [
  "/dev/net/tun",
  "/dev/sgx_enclave",
  "/var/run/aesmd/aesm.socket",
]


```


## direction approach command

```bash 
gramine-sgx-sign --manifest open5gs-upfd.manifest  --output open5gs-upfd.manifest.sgx &&  sudo gramine-sgx open5gs-upfd
```
