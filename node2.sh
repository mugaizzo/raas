#!/bin/bash

set -ex


.~/linode-open5gs-roaming/bin/deploy-open5gs.sh #runs smoothly
sudo ~/linode-open5gs-roaming/bin/expand_pub_ip_node1.sh # needs testing 
sudo cp ~/linode-open5gs-roaming/etc/node2/* /var/tmp/open5gs/configs/open5gs/ #runs smoothly
sudo ~/linode-open5gs-roaming/bin/edit_hosts_node2.sh # works smoothly
.~/linode-open5gs-roaming/bin/install_PacketRusher.sh # works smoothly
.~/linode-open5gs-roaming/bin/run_core_tmux_node2.sh # needs works (main work area!)
sudo ~/linode-open5gs-roaming/bin/install-user-node2.sh # never been checked

# MUGAHED: below is for srsRAN and we don't need it for now, currently we are  using PacketRusher for roaming scenario.
#
#for srs_type, type_hash in DEFAULT_SRS_HASHES.items():
#    cmd = "{} '{}' {}".format("sudo ~/linode-open5gs-roaming/bin/deploy-srs.sh", type_hash, srs_type)
#    node.addService(rspec.Execute(shell="bash", command=cmd))

