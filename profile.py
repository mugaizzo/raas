import os
import geni.portal as portal
import geni.rspec.pg as rspec
import geni.urn as URN
import geni.rspec.emulab.pnext as PN


pc = portal.Context()

node_types = [
    ("d430", "Emulab, d430"),
    ("d740", "Emulab, d740"),
]


node_os = [ "urn:publicid:IDN+emulab.net+image+emulab-ops//UBUNTU22-64-STD", "urn:publicid:IDN+emulab.net+image+emulab-ops//CENTOS8S-64-STD", "urn:publicid:IDN+emulab.net+image+emulab-ops//CENTOS9S-64-STD"]


BIN_PATH = "/local/repository/bin"
OPEN5GS_DEPLOY_SCRIPT = os.path.join(BIN_PATH, "deploy-open5gs.sh")
OPEN5GS_INSTALLATION = "sudo -u `geni-get user_urn | cut -f4 -d+` -Hi sudo /bin/sh -c '" + OPEN5GS_DEPLOY_SCRIPT +" >/local/logs/setup.log 2>&1'"

pc.defineParameter(
    name="node1type",
    description="Type of compute node to used for node 1",
    typ=portal.ParameterType.STRING,
    defaultValue=node_types[0],
    legalValues=node_types,
)
pc.defineParameter(
    name="node2type",
    description="Type of compute node to used for node 2",
    typ=portal.ParameterType.STRING,
    defaultValue=node_types[0],
    legalValues=node_types,
)


pc.defineParameter(
    name="node1_ostype",
    description="Type of OS to used for node 1",
    typ=portal.ParameterType.STRING,
    defaultValue=node_os[0],
    legalValues=node_os,
)

pc.defineParameter(
    name="node2_ostype",
    description="Type of OS to used for node 2",
    typ=portal.ParameterType.STRING,
    defaultValue=node_os[0],
    legalValues=node_os,
)




params = pc.bindParameters()
pc.verifyParameters()
request = pc.makeRequestRSpec()




node = request.RawPC("node")
node.hardware_type = params.node1type
node.disk_image = params.node1_ostype
node.addService(rspec.Execute(shell="bash", command=OPEN5GS_INSTALLATION))



node2 = request.RawPC("node2")
node2.hardware_type = params.node2type
node2.disk_image = params.node2_ostype
node2.addService(rspec.Execute(shell="bash", command=OPEN5GS_INSTALLATION))





iface1 = node.addInterface("to_operator_B")
iface1.component_id = "eth1"
iface1.addAddress(rspec.IPv4Address("10.10.1.1", "255.255.255.0"))

iface2 = node2.addInterface("to_operator_A")
iface2.component_id = "eth1"
iface2.addAddress(rspec.IPv4Address("10.10.1.2", "255.255.255.0"))

link = request.LAN("lan")
link.addInterface(iface1)
link.addInterface(iface2)

pc.printRequestRSpec(request)