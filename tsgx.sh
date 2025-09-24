#!/bin/bash

set -e 


docker build  --no-cache -t open5gsapt .

docker image rm -f gsc-open5gsapt


(cd ~/gsc/ && ./gsc build  open5gsapt ~/gsc/test/generic.manifest -c ~/gsc/config.yaml.template)


(cd ~/gsc && ./gsc sign-image open5gsapt ~/.config/gramine/enclave-key.pem -c config.yaml.template)


docker run --rm --cap-add=NET_ADMIN --network=host --device=/dev/net/tun --device=/dev/sgx_enclave -v /var/run/aesmd/aesm.socket:/var/run/aesmd/aesm.socket  gsc-open5gsapt
