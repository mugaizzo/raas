#!/bin/bash

set -ex


~/raa-s-global-scripts/bin/expand_pub_ip_ue.sh 
~/raa-s-global-scripts/bin/install_PacketRusher.sh 
~/raa-s-global-scripts/bin/run_core_tmux_ue.sh  

