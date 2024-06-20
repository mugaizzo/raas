#!/bin/bash

set -ex


~/raa-s-global-scripts/bin/deploy-open5gs.sh #runs smoothly
sudo ~/raa-s-global-scripts/bin/expand_pub_ip_node1.sh # needs testing 
sudo cp ~/raa-s-global-scripts/etc/node2/* /var/tmp/open5gs/configs/open5gs/ #runs smoothly
sudo ~/raa-s-global-scripts/bin/edit_hosts_node2.sh # works smoothly
~/raa-s-global-scripts/bin/install_PacketRusher.sh # works smoothly
~/raa-s-global-scripts/bin/run_core_tmux_node2.sh # needs works (main work area!)
sudo ~/raa-s-global-scripts/bin/install-user-node2.sh # never been checked

# MUGAHED: below is for srsRAN and we don't need it for now, currently we are  using PacketRusher for roaming scenario.
#
#for srs_type, type_hash in DEFAULT_SRS_HASHES.items():
#    cmd = "{} '{}' {}".format("sudo ~/raa-s-global-scripts/bin/deploy-srs.sh", type_hash, srs_type)
#    node.addService(rspec.Execute(shell="bash", command=cmd))

