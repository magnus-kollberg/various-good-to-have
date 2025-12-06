#!/usr/bin/env python3.10

from CA0101001 import CA0101001_pb2 as CA

ca_id = "CA010000000AA000001"
cu_id = "CU010000000AA000002"

# Create CA data object, init some properyies and serialize it
ca = CA.Data()
ca.readonlydata.property.cartridge_id_key.major = 1
ca.readonlydata.property.cartridge_id_key.minor = 1
ca.readonlydata.property.serial_nr.unique_id = ca_id.encode('utf-8')
ca.readwritedata.pairing_info.ctrl_unit_serial_nr.unique_id = cu_id.encode('utf-8')
data = ca.SerializeToString()

# Create CA data object, de-serialize it and print it
ca = CA.Data()
ca.ParseFromString(data)

print(ca)
