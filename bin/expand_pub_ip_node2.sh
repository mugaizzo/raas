#!/bin/bash

set -ex


PUB_IP=$(dig @resolver1.opendns.com myip.opendns.com +short )

# 
find  ~/linode-open5gs-roaming ! -name 'expand_pub_ip*' -type f -exec sed -i "s/node2_pub_IP/$PUB_IP/g" {} \;

