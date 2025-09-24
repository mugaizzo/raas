cd open5gs/
mv lib/tun/tun/ lib/tun/
mv lib/tun/tun lib/tun/
mv lib/tun/tun/* lib/tun/
ll lib/tun/tun
rm -r lib/tun/tun
ll lib/tun/
exot
exit
sudo apt update 
sudo apt install build-essential
sudo add-apt-repository ppa:neovim-ppa/unstable
sudo apt update 
sudo apt install neovim 
mkdir .config
ll .config/
sudo apt install npm 
v
neovim 
nvim
sudo apt install python3.10-venv
nvim
cd .config/nvim/
ll
cd lua/
ll
cd plugins/
ll
nvim neo-tree.lua 
nvim
nvim neo-tree.lua 
nvimm
nvim
sudo apt update
$ sudo apt install gnupg
$ curl -fsSL https://pgp.mongodb.com/server-8.0.asc | sudo gpg -o /usr/share/keyrings/mongodb-server-8.0.gpg --dearmor
sudo apt install gnupg
$ curl -fsSL https://pgp.mongodb.com/server-8.0.asc | sudo gpg -o /usr/share/keyrings/mongodb-server-8.0.gpg --dearmor
curl -fsSL https://pgp.mongodb.com/server-8.0.asc | sudo gpg -o /usr/share/keyrings/mongodb-server-8.0.gpg --dearmor
cd
echo "deb [ arch=amd64,arm64 signed-by=/usr/share/keyrings/mongodb-server-8.0.gpg] https://repo.mongodb.org/apt/ubuntu jammy/mongodb-org/8.0 multiverse" | sudo tee /etc/apt/sources.list.d/mongodb-org-8.0.list
sudo apt update 
sudo apt install -y mongodb-org
sudo systemctl start mongod
sudo systemctl status mongod
sudo systemctl enable mongod
sudo ip tuntap add name ogstun mode tun && sudo ip addr add 10.45.0.1/16 dev ogstun && sudo ip addr add 2001:db8:cafe::1/48 dev ogstun && sudo ip link set ogstun up
sudo apt install python3-pip python3-setuptools python3-wheel ninja-build build-essential flex bison git cmake libsctp-dev libgnutls28-dev libgcrypt-dev libssl-dev libmongoc-dev libbson-dev libyaml-dev libnghttp2-dev libmicrohttpd-dev libcurl4-gnutls-dev libnghttp2-dev libtins-dev libtalloc-dev meson
if apt-cache show libidn-dev > /dev/null 2>&1; then     sudo apt-get install -y --no-install-recommends libidn-dev; else     sudo apt-get install -y --no-install-recommends libidn11-dev; fi
git clone https://github.com/open5gs/open5gs
cd open5gs/
meson build --prefix=`pwd`/install
ninja -C build
nvim
exit
sudo apt install xclip
cd open5gs/
vim
nvim
xlip
xclip
nvim
ll ~/.config/nvim/
ll
rm 1
nvim
exit
cd open5gs/
nvim
exit
nvim 
nvim .config/nvim/lua/vim-options.lua 
cd open5gs/
nvim
nvim .config/nvim/lua/vim-options.lua 
ll
nvim ~/.config/nvim/lua/vim-options.lua 
nvim
ls
cd open5gs/
ninja -C build
exi
exit
/users/mugahed/open5gs/build/src/upf/open5gs-upfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
/users/mugahed/open5gs/build/src/smf/open5gs-smfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
/users/mugahed/open5gs/build/src/ausf/open5gs-ausfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
/users/mugahed/open5gs/build/src/scp/open5gs-scpd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
/users/mugahed/open5gs/build/src/nrf/open5gs-nrfd -e error -c /users/mugahed/open5gs/build/configs/sample.c
/users/mugahed/open5gs/build/src/nrf/open5gs-nrfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
/users/mugahed/open5gs/build/src/upf/open5gs-upfd -e debug -c /users/mugahed/open5gs/build/configs/sample.yaml
sudo pkill open5gs 
exit
/users/mugahed/open5gs/build/src/smf/open5gs-smfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
/users/mugahed/open5gs/build/src/amf/open5gs-amfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
/users/mugahed/open5gs/build/src/udr/open5gs-udrd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
/users/mugahed/open5gs/build/src/bsf/open5gs-bsfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
/users/mugahed/open5gs/build/src/nssf/open5gs-nssfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
/users/mugahed/open5gs/build/src/pcf/open5gs-pcfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
nvim /users/mugahed/open5gs/build/configs/sample.yaml
sudo ./build/tests/registration/registration
nvim /users/mugahed/open5gs/build/configs/sample.yaml
sudo pkill open5gs 
exit
/users/mugahed/open5gs/build/src/udm/open5gs-udmd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
/users/mugahed/open5gs/build/src/upf/open5gs-upfd -e debug -c /users/mugahed/open5gs/build/configs/sample.yaml
sudo pkill open5gs 
/users/mugahed/open5gs/build/src/upf/open5gs-upfd -e debug -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
sudo ./build/tests/registration/registration  -e debug 2>&1 normalCase.log
ll normalCase.log 
ll normalCase.log -h
nvim normalCase.log 
less -R normalCase.log 
less -NR normalCase.log 
cd ../open5gs
sudo pkill open5gs 
sudo ./build/tests/registration/registration  -e debug 2>&1 errorCase.log
sudo pkill open5gs 
sudo ./build/tests/registration/registration  -e debug 2>&1 errorCase.log
ps aux | grep open5gs 
sudo ./build/tests/registration/registration  
sudo pkill open5gs 
ll 
sudo ./build/tests/registration/registration  > erroCase.log 2>&1
sudo pkill open5gs 
sudo ./build/tests/registration/registration -e debug   > erroCase.log 2>&1
less -NR erroCase.log 
cd ../open5gs2/
sudo pkill open5gs 
sudo ./build/tests/registration/registration  -e error 2>&1 normalCaseError.log
cd ../open5gs
sudo pkill open5gs 
cd ../open5gs2
sudo ./build/tests/registration/registration  -e error 2>&1 normalCaseError.log
sudo pkill open5gs 
cd ../open5gs
sudo ./build/tests/registration/registration  -e error 2>&1 normalCaseError.log
cd ../open5gs
sudo pkill open5gs 
sudo ./build/tests/registration/registration  -e error > normalCaseError.log 2>&1
less -NR normalCaseError.log 
sudo pkill open5gs 
sudo ./build/tests/registration/registration  -e warn > normalCaseWarn.log 2>&1
less -NR normalCaseWarn.log 
sudo pkill open5gs 
sudo ./build/tests/registration/registration  -e info  > normalCaseinfo.log 2>&1
less -NR normalCaseinfo.log 
cd lib/tun/
ll
history 
history -500
history -n 500
history --hellp
history --hell
history --hep
history --help
history -n
cd open5gs/
mv lib/tun/tun/ lib/tun/
mv lib/tun/tun lib/tun/
mv lib/tun/tun/* lib/tun/
ll lib/tun/tun
rm -r lib/tun/tun
ll lib/tun/
exot
exit
sudo apt update 
sudo apt install build-essential
sudo add-apt-repository ppa:neovim-ppa/unstable
sudo apt update 
sudo apt install neovim 
mkdir .config
ll .config/
sudo apt install npm 
v
neovim 
nvim
sudo apt install python3.10-venv
nvim
cd .config/nvim/
ll
cd lua/
ll
cd plugins/
ll
nvim neo-tree.lua 
nvim
nvim neo-tree.lua 
nvimm
nvim
sudo apt update
$ sudo apt install gnupg
$ curl -fsSL https://pgp.mongodb.com/server-8.0.asc | sudo gpg -o /usr/share/keyrings/mongodb-server-8.0.gpg --dearmor
sudo apt install gnupg
$ curl -fsSL https://pgp.mongodb.com/server-8.0.asc | sudo gpg -o /usr/share/keyrings/mongodb-server-8.0.gpg --dearmor
curl -fsSL https://pgp.mongodb.com/server-8.0.asc | sudo gpg -o /usr/share/keyrings/mongodb-server-8.0.gpg --dearmor
cd
echo "deb [ arch=amd64,arm64 signed-by=/usr/share/keyrings/mongodb-server-8.0.gpg] https://repo.mongodb.org/apt/ubuntu jammy/mongodb-org/8.0 multiverse" | sudo tee /etc/apt/sources.list.d/mongodb-org-8.0.list
sudo apt update 
sudo apt install -y mongodb-org
sudo systemctl start mongod
sudo systemctl status mongod
sudo systemctl enable mongod
sudo ip tuntap add name ogstun mode tun && sudo ip addr add 10.45.0.1/16 dev ogstun && sudo ip addr add 2001:db8:cafe::1/48 dev ogstun && sudo ip link set ogstun up
sudo apt install python3-pip python3-setuptools python3-wheel ninja-build build-essential flex bison git cmake libsctp-dev libgnutls28-dev libgcrypt-dev libssl-dev libmongoc-dev libbson-dev libyaml-dev libnghttp2-dev libmicrohttpd-dev libcurl4-gnutls-dev libnghttp2-dev libtins-dev libtalloc-dev meson
if apt-cache show libidn-dev > /dev/null 2>&1; then     sudo apt-get install -y --no-install-recommends libidn-dev; else     sudo apt-get install -y --no-install-recommends libidn11-dev; fi
git clone https://github.com/open5gs/open5gs
cd open5gs/
meson build --prefix=`pwd`/install
ninja -C build
nvim
exit
sudo apt install xclip
cd open5gs/
vim
nvim
xlip
xclip
nvim
ll ~/.config/nvim/
ll
rm 1
nvim
exit
cd open5gs/
nvim
exit
nvim 
nvim .config/nvim/lua/vim-options.lua 
cd open5gs/
nvim
nvim .config/nvim/lua/vim-options.lua 
ll
nvim ~/.config/nvim/lua/vim-options.lua 
nvim
ls
cd open5gs/
ninja -C build
exi
exit
/users/mugahed/open5gs/build/src/upf/open5gs-upfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
/users/mugahed/open5gs/build/src/smf/open5gs-smfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
/users/mugahed/open5gs/build/src/ausf/open5gs-ausfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
/users/mugahed/open5gs/build/src/scp/open5gs-scpd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
/users/mugahed/open5gs/build/src/nrf/open5gs-nrfd -e error -c /users/mugahed/open5gs/build/configs/sample.c
/users/mugahed/open5gs/build/src/nrf/open5gs-nrfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
/users/mugahed/open5gs/build/src/upf/open5gs-upfd -e debug -c /users/mugahed/open5gs/build/configs/sample.yaml
sudo pkill open5gs 
exit
/users/mugahed/open5gs/build/src/smf/open5gs-smfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
/users/mugahed/open5gs/build/src/amf/open5gs-amfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
/users/mugahed/open5gs/build/src/udr/open5gs-udrd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
/users/mugahed/open5gs/build/src/bsf/open5gs-bsfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
/users/mugahed/open5gs/build/src/nssf/open5gs-nssfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
/users/mugahed/open5gs/build/src/pcf/open5gs-pcfd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
nvim /users/mugahed/open5gs/build/configs/sample.yaml
sudo ./build/tests/registration/registration
nvim /users/mugahed/open5gs/build/configs/sample.yaml
sudo pkill open5gs 
exit
/users/mugahed/open5gs/build/src/udm/open5gs-udmd -e error -c /users/mugahed/open5gs/build/configs/sample.yaml
/users/mugahed/open5gs/build/src/upf/open5gs-upfd -e debug -c /users/mugahed/open5gs/build/configs/sample.yaml
sudo pkill open5gs 
/users/mugahed/open5gs/build/src/upf/open5gs-upfd -e debug -c /users/mugahed/open5gs/build/configs/sample.yaml
exit
exit 10
