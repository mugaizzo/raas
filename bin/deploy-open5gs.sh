#!/bin/bash

set -ex

sudo apt update
sudo apt install gnupg

curl -fsSL https://pgp.mongodb.com/server-6.0.asc | sudo gpg -o /usr/share/keyrings/mongodb-server-6.0.gpg --dearmor

echo "deb [ arch=amd64,arm64 signed-by=/usr/share/keyrings/mongodb-server-6.0.gpg] https://repo.mongodb.org/apt/ubuntu jammy/mongodb-org/6.0 multiverse" | sudo tee /etc/apt/sources.list.d/mongodb-org-6.0.list


sudo apt update	
sudo apt install -y mongodb-org

sudo systemctl start mongod
sudo systemctl status mongod
#sudo systemctl enable mongod

# nat port forwarding 
sudo sysctl -w net.ipv4.ip_forward=1
sudo systemctl stop ufw
#sudo iptables -I FORWARD 1 -j ACCEPT
#sudo iptables -t nat -A POSTROUTING -o enp0s3 -j MASQUERADE


sudo ip tuntap add name ogstun mode tun
sudo ip addr add 10.45.0.1/16 dev ogstun
sudo ip addr add 2001:db8:cafe::1/48 dev ogstun
sudo ip link set ogstun up

# sudo ip tuntap add name ogstun2 mode tun
# sudo ip addr add 10.46.0.1/16 dev ogstun2
# sudo ip addr add 2001:db8:caff::1/48 dev ogstun2
# sudo ip link set ogstun2 up

sudo apt install -y python3-pip python3-setuptools python3-wheel ninja-build build-essential flex bison git cmake libsctp-dev libgnutls28-dev libgcrypt-dev libssl-dev libidn11-dev libmongoc-dev libbson-dev libyaml-dev libnghttp2-dev libmicrohttpd-dev libcurl4-gnutls-dev libnghttp2-dev libtins-dev libtalloc-dev meson


# sudo git clone https://github.com/open5gs/open5gs /var/tmp/open5gs
# sudo git clone https://gitlab.flux.utah.edu/mugahed/raas-source-code.git /var/tmp/raas

sudo git clone https://github.com/mugaizzo/open5gs /var/tmp/open5gs

# sudo mkdir /var/tmp/open5gs && sudo tar -xvzf /var/tmp/raas/open5gs_smf_slct_fun.tar.gz -C /var/tmp/open5gs && sudo mv /var/tmp/open5gs/open5gs_smf_slct_fun/* /var/tmp/open5gs/ 

cd /var/tmp/open5gs
sudo git checkout nonblocking
sudo meson build --prefix="$(pwd)"/install
sudo ninja -C build install
