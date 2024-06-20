#!/bin/bash

set -ex

# Check if at least one argument is provided
if [ $# -eq 0 ]; then
  echo "Error: Please provide the remote host IP."
  exit 1
fi

# Assign the first argument to a variable named "var"
remote_host="$1"

~/raa-s-global-scripts/bin/deploy-open5gs.sh #runs smoothly
~/raa-s-global-scripts/bin/expand_pub_ip_node1.sh $remote_host # needs testing 
sudo cp ~/raa-s-global-scripts/etc/node1/* /var/tmp/open5gs/configs/open5gs/ #runs smoothly
sudo ~/raa-s-global-scripts/bin/edit_hosts_node1.sh # works smoothly
~/raa-s-global-scripts/bin/install_PacketRusher.sh # works smoothly
~/raa-s-global-scripts/bin/run_core_tmux_node1.sh # needs testing 
sudo ~/raa-s-global-scripts/bin/install-user-node1.sh # never been checked

# MUGAHED: below is for srsRAN and we don't need it for now, currently we are  using PacketRusher for roaming scenario.
#
#for srs_type, type_hash in DEFAULT_SRS_HASHES.items():
#    cmd = "{} '{}' {}".format("sudo ~/raa-s-global-scripts/bin/deploy-srs.sh", type_hash, srs_type)
#    node.addService(rspec.Execute(shell="bash", command=cmd))

