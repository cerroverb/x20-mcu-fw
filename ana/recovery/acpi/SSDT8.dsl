/*
 * Intel ACPI Component Architecture
 * AML/ASL+ Disassembler version 20260930 (64-bit version)
 * Copyright (c) 2000 - 2026 Intel Corporation
 * 
 * Disassembling to symbolic ASL+ operators
 *
 * Disassembly of SSDT8
 *
 * Original Table Header:
 *     Signature        "SSDT"
 *     Length           0x000216A9 (136873)
 *     Revision         0x02
 *     Checksum         0xA8
 *     OEM ID           "AMD"
 *     OEM Table ID     "OEMACP"
 *     OEM Revision     0x00000002 (2)
 *     Compiler ID      "INTL"
 *     Compiler Version 0x20230628 (539166248)
 */
DefinitionBlock ("", "SSDT", 2, "AMD", "OEMACP", 0x00000002)
{
    External (_SB_.PCI0.GPPA.ACP_, DeviceObj)
    External (G104, IntObj)

    Scope (\_SB)
    {
        Device (AUDC)
        {
            Name (_HID, "ACPI0018")  // _HID: Hardware ID
            Name (_DSD, Package (0x04)  // _DSD: Device-Specific Data
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-interface-revision", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-count", 
                        0x08
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x08)
                {
                    Package (0x02)
                    {
                        "acpi-acd-endpoint-0-properties", 
                        "EP00"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-1-properties", 
                        "EP01"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-2-properties", 
                        "EP02"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-3-properties", 
                        "EP03"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-4-properties", 
                        "EP04"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-5-properties", 
                        "EP05"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-6-properties", 
                        "EP06"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-7-properties", 
                        "EP07"
                    }
                }
            })
            Name (EP00, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acpi-acd-endpoint-friendly-name", 
                        "Aggregated Speaker"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-config-count", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-id", 
                        One
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "acpi-acd-endpoint-config-0-properties", 
                        "EC00"
                    }
                }
            })
            Name (EC00, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acpi-acd-config-priority", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-config-friendly-name", 
                        "Aggregated_Speaker_With_DSP"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-ordering", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-count", 
                        0x02
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-collection-0-properties", 
                        "CC00"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-1-properties", 
                        "AG00"
                    }
                }
            })
            Name (CC00, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-device-namestring", 
                        "\\_SB.PC00.HDAS"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-device-type", 
                        Zero
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "msft-acx-properties", 
                        "AC00"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-vendor-collection-properties", 
                        "VN00"
                    }
                }
            })
            Name (AC00, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "msft-acx-factory-circuit", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "msft-acx-core-circuit", 
                        Zero
                    }
                }
            })
            Method (VN00, 0, Serialized)
            {
                Name (VNER, Package (0x02)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x16)
                    {
                        Package (0x02)
                        {
                            "acpi-vendor-id", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "acpi-vendor-config-type", 
                            "Streaming_Speaker"
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-aggregated-endpoint", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-collection-count", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-type", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-data-port-number", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-aggregated", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-collection-count", 
                            0x02
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-id", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-controller-id", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-device-function-id", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-device-manufacturer-id", 
                            0x0102
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-device-unique-id", 
                            0x08
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-mask", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-data-port-number", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-id", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-controller-id", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-device-function-id", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-device-manufacturer-id", 
                            0x0102
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-device-unique-id", 
                            0x0B
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-mask", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-data-port-number", 
                            One
                        }
                    }
                })
                Name (VNPR, Package (0x02)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x16)
                    {
                        Package (0x02)
                        {
                            "acpi-vendor-id", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "acpi-vendor-config-type", 
                            "Streaming_Speaker"
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-aggregated-endpoint", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-collection-count", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-type", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-data-port-number", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-aggregated", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-collection-count", 
                            0x02
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-id", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-controller-id", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-device-function-id", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-device-manufacturer-id", 
                            0x0102
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-device-unique-id", 
                            0x08
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-mask", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-data-port-number", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-id", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-controller-id", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-device-function-id", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-device-manufacturer-id", 
                            0x0102
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-device-unique-id", 
                            0x0B
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-mask", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-stream-channel-data-port-number", 
                            One
                        }
                    }
                })
                If ((G104 == One))
                {
                    Return (VNER) /* \_SB_.AUDC.VN00.VNER */
                }
                Else
                {
                    Return (VNPR) /* \_SB_.AUDC.VN00.VNPR */
                }
            }

            Name (AG00, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acpi-acd-config-priority", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-config-friendly-name", 
                        "Speaker_Aggregation"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-ordering", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-count", 
                        0x02
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-collection-0-properties", 
                        "CC01"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-1-properties", 
                        "CC02"
                    }
                }
            })
            Name (CC01, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x04)
                {
                    Package (0x02)
                    {
                        "acpi-acd-device-namestring", 
                        "\\_SB.PCI0.GPPA.ACP.SDWC.SW25.AF01"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-device-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-id", 
                        0x18
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-type", 
                        0x0380
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "msft-acx-properties", 
                        "AC01"
                    }
                }
            })
            Name (CC02, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x04)
                {
                    Package (0x02)
                    {
                        "acpi-acd-device-namestring", 
                        "\\_SB.PCI0.GPPA.ACP.SDWC.SW26.AF01"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-device-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-id", 
                        0x18
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-type", 
                        0x0380
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "msft-acx-properties", 
                        "AC01"
                    }
                }
            })
            Name (AC01, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "msft-acx-factory-circuit", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "msft-acx-core-circuit", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "msft-acx-aggregated-circuit", 
                        One
                    }
                }
            })
            Name (EP01, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acpi-acd-endpoint-friendly-name", 
                        "MicrophoneArray"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-config-count", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-id", 
                        0x02
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "acpi-acd-endpoint-config-0-properties", 
                        "EC10"
                    }
                }
            })
            Name (EC10, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acpi-acd-config-priority", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-config-friendly-name", 
                        "MicrophoneArray_With_DSP"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-ordering", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-count", 
                        0x02
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-collection-0-properties", 
                        "CC10"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-1-properties", 
                        "CC11"
                    }
                }
            })
            Name (CC10, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-device-namestring", 
                        "\\_SB.PC00.HDAS"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-device-type", 
                        Zero
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "msft-acx-properties", 
                        "AC10"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-vendor-collection-properties", 
                        "VN10"
                    }
                }
            })
            Name (AC10, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "msft-acx-factory-circuit", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "msft-acx-core-circuit", 
                        Zero
                    }
                }
            })
            Name (VN10, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acpi-vendor-id", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-vendor-config-type", 
                        "Streaming_MicrophoneArray"
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-collection-count", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-data-port-number", 
                        0x06
                    }
                }
            })
            Name (CC11, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x04)
                {
                    Package (0x02)
                    {
                        "acpi-acd-device-namestring", 
                        "\\_SB.PCI0.GPPA.ACP.SDWC.SW22.AF02"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-device-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-id", 
                        0x26
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-type", 
                        0x0205
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "msft-acx-properties", 
                        "AC11"
                    }
                }
            })
            Name (AC11, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "msft-acx-factory-circuit", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "msft-acx-core-circuit", 
                        One
                    }
                }
            })
            Name (EP02, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acpi-acd-endpoint-friendly-name", 
                        "Headphones"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-config-count", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-id", 
                        0x03
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "acpi-acd-endpoint-config-0-properties", 
                        "EC20"
                    }
                }
            })
            Name (EC20, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acpi-acd-config-priority", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-config-friendly-name", 
                        "Headphones_With_DSP"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-ordering", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-count", 
                        0x02
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-collection-0-properties", 
                        "CC20"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-1-properties", 
                        "CC21"
                    }
                }
            })
            Name (CC20, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-device-namestring", 
                        "\\_SB.PC00.HDAS"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-device-type", 
                        Zero
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "msft-acx-properties", 
                        "AC20"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-vendor-collection-properties", 
                        "VN20"
                    }
                }
            })
            Name (AC20, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "msft-acx-factory-circuit", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "msft-acx-core-circuit", 
                        Zero
                    }
                }
            })
            Name (VN20, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acpi-vendor-id", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-vendor-config-type", 
                        "Streaming_Headphones"
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-collection-count", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-data-port-number", 
                        One
                    }
                }
            })
            Name (CC21, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x04)
                {
                    Package (0x02)
                    {
                        "acpi-acd-device-namestring", 
                        "\\_SB.PCI0.GPPA.ACP.SDWC.SW22.AF01"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-device-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-id", 
                        0x06
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-type", 
                        0x06C0
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "msft-acx-properties", 
                        "AC21"
                    }
                }
            })
            Name (EP03, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acpi-acd-endpoint-friendly-name", 
                        "LineOut"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-config-count", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-id", 
                        0x03
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "acpi-acd-endpoint-config-0-properties", 
                        "EC30"
                    }
                }
            })
            Name (EC30, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acpi-acd-config-priority", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-config-friendly-name", 
                        "LineOut_With_DSP"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-ordering", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-count", 
                        0x02
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-collection-0-properties", 
                        "CC30"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-1-properties", 
                        "CC31"
                    }
                }
            })
            Name (CC30, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-device-namestring", 
                        "\\_SB.PC00.HDAS"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-device-type", 
                        Zero
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "msft-acx-properties", 
                        "AC20"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-vendor-collection-properties", 
                        "VN30"
                    }
                }
            })
            Name (VN30, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acpi-vendor-id", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-vendor-config-type", 
                        "Streaming_LineOut"
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-collection-count", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-data-port-number", 
                        One
                    }
                }
            })
            Name (CC31, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x04)
                {
                    Package (0x02)
                    {
                        "acpi-acd-device-namestring", 
                        "\\_SB.PCI0.GPPA.ACP.SDWC.SW22.AF01"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-device-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-id", 
                        0x07
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-type", 
                        0x0690
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "msft-acx-properties", 
                        "AC21"
                    }
                }
            })
            Name (EP04, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acpi-acd-endpoint-friendly-name", 
                        "HeadsetOutput"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-config-count", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-id", 
                        0x03
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "acpi-acd-endpoint-config-0-properties", 
                        "EC40"
                    }
                }
            })
            Name (EC40, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acpi-acd-config-priority", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-config-friendly-name", 
                        "HeadsetOutput_With_DSP"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-ordering", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-count", 
                        0x02
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-collection-0-properties", 
                        "CC40"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-1-properties", 
                        "CC41"
                    }
                }
            })
            Name (CC40, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-device-namestring", 
                        "\\_SB.PC00.HDAS"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-device-type", 
                        Zero
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "msft-acx-properties", 
                        "AC20"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-vendor-collection-properties", 
                        "VN40"
                    }
                }
            })
            Name (VN40, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acpi-vendor-id", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-vendor-config-type", 
                        "Streaming_HeadsetOutput"
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-collection-count", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-data-port-number", 
                        One
                    }
                }
            })
            Name (CC41, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x04)
                {
                    Package (0x02)
                    {
                        "acpi-acd-device-namestring", 
                        "\\_SB.PCI0.GPPA.ACP.SDWC.SW22.AF01"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-device-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-id", 
                        0x48
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-type", 
                        0x06D0
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "msft-acx-properties", 
                        "AC21"
                    }
                }
            })
            Name (EP05, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acpi-acd-endpoint-friendly-name", 
                        "Microphone"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-config-count", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-id", 
                        0x04
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "acpi-acd-endpoint-config-0-properties", 
                        "EC50"
                    }
                }
            })
            Name (EC50, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acpi-acd-config-priority", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-config-friendly-name", 
                        "Microphone_With_DSP"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-ordering", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-count", 
                        0x02
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-collection-0-properties", 
                        "CC50"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-1-properties", 
                        "CC51"
                    }
                }
            })
            Name (CC50, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-device-namestring", 
                        "\\_SB.PC00.HDAS"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-device-type", 
                        Zero
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "msft-acx-properties", 
                        "AC20"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-vendor-collection-properties", 
                        "VN50"
                    }
                }
            })
            Name (VN50, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acpi-vendor-id", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-vendor-config-type", 
                        "Streaming_Microphone"
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-collection-count", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-data-port-number", 
                        0x02
                    }
                }
            })
            Name (CC51, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x04)
                {
                    Package (0x02)
                    {
                        "acpi-acd-device-namestring", 
                        "\\_SB.PCI0.GPPA.ACP.SDWC.SW22.AF01"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-device-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-id", 
                        0x08
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-type", 
                        0x06A0
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "msft-acx-properties", 
                        "AC21"
                    }
                }
            })
            Name (EP06, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acpi-acd-endpoint-friendly-name", 
                        "LineIn"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-config-count", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-id", 
                        0x04
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "acpi-acd-endpoint-config-0-properties", 
                        "EC60"
                    }
                }
            })
            Name (EC60, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acpi-acd-config-priority", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-config-friendly-name", 
                        "LineIn_With_DSP"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-ordering", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-count", 
                        0x02
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-collection-0-properties", 
                        "CC60"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-1-properties", 
                        "CC61"
                    }
                }
            })
            Name (CC60, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-device-namestring", 
                        "\\_SB.PC00.HDAS"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-device-type", 
                        Zero
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "msft-acx-properties", 
                        "AC20"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-vendor-collection-properties", 
                        "VN60"
                    }
                }
            })
            Name (VN60, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acpi-vendor-id", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-vendor-config-type", 
                        "Streaming_LineIn"
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-collection-count", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-data-port-number", 
                        0x02
                    }
                }
            })
            Name (CC61, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x04)
                {
                    Package (0x02)
                    {
                        "acpi-acd-device-namestring", 
                        "\\_SB.PCI0.GPPA.ACP.SDWC.SW22.AF01"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-device-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-id", 
                        0x09
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-type", 
                        0x0680
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "msft-acx-properties", 
                        "AC21"
                    }
                }
            })
            Name (EP07, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acpi-acd-endpoint-friendly-name", 
                        "HeadsetMic"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-config-count", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-endpoint-id", 
                        0x04
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "acpi-acd-endpoint-config-0-properties", 
                        "EC70"
                    }
                }
            })
            Name (EC70, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acpi-acd-config-priority", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-config-friendly-name", 
                        "HeadsetMic_With_DSP"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-ordering", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-count", 
                        0x02
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-collection-0-properties", 
                        "CC70"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-collection-1-properties", 
                        "CC71"
                    }
                }
            })
            Name (CC70, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acpi-acd-device-namestring", 
                        "\\_SB.PC00.HDAS"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-device-type", 
                        Zero
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "msft-acx-properties", 
                        "AC20"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-vendor-collection-properties", 
                        "VN70"
                    }
                }
            })
            Name (VN70, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acpi-vendor-id", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-vendor-config-type", 
                        "Streaming_HeadsetMic"
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-collection-count", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-stream-data-port-number", 
                        0x02
                    }
                }
            })
            Name (CC71, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x04)
                {
                    Package (0x02)
                    {
                        "acpi-acd-device-namestring", 
                        "\\_SB.PCI0.GPPA.ACP.SDWC.SW22.AF01"
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-device-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-id", 
                        0x43
                    }, 

                    Package (0x02)
                    {
                        "acpi-acd-sdca-terminal-type", 
                        0x06D0
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "msft-acx-properties", 
                        "AC21"
                    }
                }
            })
            Name (AC21, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "msft-acx-factory-circuit", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "msft-acx-core-circuit", 
                        One
                    }
                }
            })
        }
    }

    Scope (\_SB.PCI0.GPPA.ACP)
    {
        Name (WOVS, 0x00)
        Method (_WOV, 0, NotSerialized)
        {
            Return (WOVS) /* \_SB_.PCI0.GPPA.ACP_.WOVS */
        }

        Name (_DSD, Package (0x02)  // _DSD: Device-Specific Data
        {
            ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
            Package (0x02)
            {
                Package (0x02)
                {
                    "acp-audio-zsc-enable", 
                    One
                }, 

                Package (0x02)
                {
                    "acp-audio-config-flag", 
                    0x00
                }
            }
        })
        Device (HDA0)
        {
            Name (_ADR, One)  // _ADR: Address
        }

        Device (PDMC)
        {
            Name (_ADR, 0x02)  // _ADR: Address
        }

        Device (I2SC)
        {
            Name (_ADR, 0x03)  // _ADR: Address
        }

        Device (BTSC)
        {
            Name (_ADR, 0x04)  // _ADR: Address
            Name (_DSD, Package (0x04)  // _DSD: Device-Specific Data
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acp-audio-device-interface-version", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-device-type", 
                        0x04
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "acp-audio-device-eps", 
                        Package (0x02)
                        {
                            "PE00", 
                            "CE00"
                        }
                    }
                }
            })
            Name (PE00, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x06)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-dsp-offload-supported", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-category", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-port", 
                        0x03
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-node", 
                        0x02
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-capabilities", 
                        Package (0x04)
                        {
                            One, 
                            0x02, 
                            0x04, 
                            0x08
                        }
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-format", 
                        "FMT0"
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-apo-fx-type", 
                        "EFX0"
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-apo-fx-type-ex", 
                        "EFX1"
                    }
                }
            })
            Name (FMT0, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-format-max-channels", 
                        0x02
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-format-sampling-frequency", 
                        Package (0x03)
                        {
                            0x1F40, 
                            0x3E80, 
                            0xBB80
                        }
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-format-bits-per-sample", 
                        Package (0x01)
                        {
                            0x10
                        }
                    }
                }
            })
            Name (EFX0, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x04)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-apo-efx-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-apo-mfx-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-apo-sfx-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-apo-efx-encoder-type", 
                        0x0100
                    }
                }
            })
            Name (EFX1, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "{591689D6-7499-4444-BFDE-BA2BE1D9A5D6}", 
                        "{00000000-0000-0000-0000-000000000000}"
                    }, 

                    Package (0x02)
                    {
                        "{E5E0FB95-F997-4EB4-9580-35A81438FE5B}", 
                        "{00000000-0000-0000-0000-000000000000}"
                    }, 

                    Package (0x02)
                    {
                        "{09DF37AE-0217-4601-A842-DEC90EEBC68F}", 
                        "{66E5A40D-4559-4019-B0F1-5F842C7E461A}"
                    }
                }
            })
            Name (CE00, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-dsp-offload-supported", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-ai-noise-reduction-supported", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-port", 
                        0x03
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-node", 
                        0x02
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-format", 
                        "FMT1"
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-apo-fx-type", 
                        "EFX2"
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-apo-fx-type-ex", 
                        "EFX3"
                    }
                }
            })
            Name (FMT1, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-format-max-channels", 
                        0x02
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-format-sampling-frequency", 
                        Package (0x02)
                        {
                            0x1F40, 
                            0x3E80
                        }
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-format-bits-per-sample", 
                        Package (0x01)
                        {
                            0x10
                        }
                    }
                }
            })
            Name (EFX2, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x04)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-apo-efx-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-apo-mfx-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-apo-sfx-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-apo-efx-encoder-type", 
                        0x0100
                    }
                }
            })
            Name (EFX3, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "{65E94A28-DE71-4154-AD49-F67C7831EA4D}", 
                        "{00000000-0000-0000-0000-000000000000}"
                    }, 

                    Package (0x02)
                    {
                        "{E5B78E46-DAA2-4827-8D84-F6C0C0306541}", 
                        "{00000000-0000-0000-0000-000000000000}"
                    }, 

                    Package (0x02)
                    {
                        "{09DF37AE-0217-4601-A842-DEC90EEBC68F}", 
                        "{66E5A40D-4559-4019-B0F1-5F842C7E461A}"
                    }
                }
            })
        }

        Device (SDWC)
        {
            Name (_ADR, 0x05)  // _ADR: Address
            Name (_DSD, Package (0x04)  // _DSD: Device-Specific Data
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x05)
                {
                    Package (0x02)
                    {
                        "acp-audio-device-interface-version", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "mipi-sdw-sw-interface-revision", 
                        0x00010000
                    }, 

                    Package (0x02)
                    {
                        "mipi-sdw-manager-list", 
                        0x03
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-aggregation-master-id", 
                        0xFFFF
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-pdo-hwid-revision", 
                        0x00010000
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "mipi-sdw-link-0-subproperties", 
                        "SWM0"
                    }, 

                    Package (0x02)
                    {
                        "mipi-sdw-link-1-subproperties", 
                        "SWM1"
                    }
                }
            })
            Method (SWM0, 0, Serialized)
            {
                Name (SWER, Package (0x02)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x0E)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-sw-interface-revision", 
                            0x00010000
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-clock-stop-mode0-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-clock-stop-mode1-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-clock-frequency", 
                            0x00B71B00
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-supported-clock-scales", 
                            Package (0x01)
                            {
                                One
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-default-frame-rate", 
                            0xBB80
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-default-frame-row-size", 
                            0x32
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-default-frame-col-size", 
                            0x0A
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-dynamic-frame-shape", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-command-error-threshold", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-enable", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-wakeup-enable", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-power-mode", 
                            0x02
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-multi-lane-enable", 
                            One
                        }
                    }
                })
                Name (SWPR, Package (0x02)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x0E)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-sw-interface-revision", 
                            0x00010000
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-clock-stop-mode0-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-clock-stop-mode1-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-clock-frequency", 
                            0x00B71B00
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-supported-clock-scales", 
                            Package (0x01)
                            {
                                One
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-default-frame-rate", 
                            0xBB80
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-default-frame-row-size", 
                            0x32
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-default-frame-col-size", 
                            0x0A
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-dynamic-frame-shape", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-command-error-threshold", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-enable", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-wakeup-enable", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-power-mode", 
                            0x02
                        }, 

                        Package (0x02)
                        {
                            "amd-sdw-multi-lane-enable", 
                            One
                        }
                    }
                })
                If ((G104 == One))
                {
                    Return (SWER) /* \_SB_.PCI0.GPPA.ACP_.SDWC.SWM0.SWER */
                }
                Else
                {
                    Return (SWPR) /* \_SB_.PCI0.GPPA.ACP_.SDWC.SWM0.SWPR */
                }
            }

            Name (SWM1, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x0E)
                {
                    Package (0x02)
                    {
                        "mipi-sdw-sw-interface-revision", 
                        0x00010000
                    }, 

                    Package (0x02)
                    {
                        "mipi-sdw-clock-stop-mode0-supported", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "mipi-sdw-clock-stop-mode1-supported", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "mipi-sdw-max-clock-frequency", 
                        0x00B71B00
                    }, 

                    Package (0x02)
                    {
                        "mipi-sdw-supported-clock-scales", 
                        Package (0x01)
                        {
                            One
                        }
                    }, 

                    Package (0x02)
                    {
                        "mipi-sdw-default-frame-rate", 
                        0xBB80
                    }, 

                    Package (0x02)
                    {
                        "mipi-sdw-default-frame-row-size", 
                        0x32
                    }, 

                    Package (0x02)
                    {
                        "mipi-sdw-default-frame-col-size", 
                        0x0A
                    }, 

                    Package (0x02)
                    {
                        "mipi-sdw-dynamic-frame-shape", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "mipi-sdw-command-error-threshold", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-enable", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-wakeup-enable", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-power-mode", 
                        0x02
                    }, 

                    Package (0x02)
                    {
                        "amd-sdw-multi-lane-enable", 
                        One
                    }
                }
            })
            Device (SW22)
            {
                Name (_ADR, 0x000130025D072101)  // _ADR: Address
                Name (_DSD, Package (0x04)  // _DSD: Device-Specific Data
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x13)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-sw-interface-revision", 
                            0x00020001
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-sdca-interface-revision", 
                            0x1000
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-sdca-interrupt-register-list", 
                            0x0F
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-commit-register-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-wake-up-unavailable", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-test-mode-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-clock-stop-mode1-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-simplified-clockstopprepare-sm-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-clockstopprepare-timeout", 
                            0x05DC
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-peripheral-channelprepare-timeout", 
                            0x96
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-clockstopprepare-hard-reset-behavior", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-highPHY-capable", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-paging-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bank-delay-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port15-read-behavior", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-manager-list", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-source-port-list", 
                            0x0454
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-sink-port-list", 
                            0x2A
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-dp-0-supported", 
                            One
                        }
                    }, 

                    ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                    Package (0x08)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-dp-0-subproperties", 
                            "DP0S"
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-dp-1-sink-subproperties", 
                            "DP1S"
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-dp-2-source-subproperties", 
                            "DP2S"
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-dp-3-sink-subproperties", 
                            "DP3S"
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-dp-4-source-subproperties", 
                            "DP4S"
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-dp-5-sink-subproperties", 
                            "DP5S"
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-dp-6-source-subproperties", 
                            "DP6S"
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-dp-10-source-subproperties", 
                            "DP10"
                        }
                    }
                })
                Name (DP0S, Package (0x04)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x07)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-port-max-wordlength", 
                            0x40
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-min-wordlength", 
                            0x08
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-role-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-bra-mode-list", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-flow-controlled", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-imp-def-response-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-simplified-channelprepare-sm", 
                            One
                        }
                    }, 

                    ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                    Package (0x01)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-port-bra-mode-0", 
                            "BRA0"
                        }
                    }
                })
                Name (BRA0, Package (0x02)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x01)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-bra-mode-bus-frequency-configs", 
                            Package (0x07)
                            {
                                0x00249F00, 
                                0x00493E00, 
                                0x005B8D80, 
                                0x005DC000, 
                                0x00927C00, 
                                0x00B71B00, 
                                0x00BB8000
                            }
                        }
                    }
                })
                Name (DP1S, Package (0x02)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x0A)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-port-wordlength-configs", 
                            Package (0x03)
                            {
                                0x10, 
                                0x14, 
                                0x18
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-data-port-type", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-grouping-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-simplified-channelprepare-sm", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-min-channel-number", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-channel-number", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-channel-combination-list", 
                            Package (0x01)
                            {
                                0x03
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-modes-supported", 
                            0x0F
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-async-buffer", 
                            0x08
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-encoding-type", 
                            One
                        }
                    }
                })
                Name (DP2S, Package (0x02)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x0A)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-port-wordlength-configs", 
                            Package (0x03)
                            {
                                0x10, 
                                0x14, 
                                0x18
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-data-port-type", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-grouping-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-simplified-channelprepare-sm", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-min-channel-number", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-channel-number", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-channel-combination-list", 
                            Package (0x01)
                            {
                                0x03
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-modes-supported", 
                            0x0F
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-async-buffer", 
                            0x08
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-encoding-type", 
                            One
                        }
                    }
                })
                Name (DP3S, Package (0x02)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x0A)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-port-wordlength-configs", 
                            Package (0x03)
                            {
                                0x10, 
                                0x14, 
                                0x18
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-data-port-type", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-grouping-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-simplified-channelprepare-sm", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-min-channel-number", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-channel-number", 
                            0x03
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-channel-combination-list", 
                            Package (0x01)
                            {
                                0x03
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-modes-supported", 
                            0x0F
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-async-buffer", 
                            0x08
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-encoding-type", 
                            One
                        }
                    }
                })
                Name (DP4S, Package (0x02)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x0A)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-port-wordlength-configs", 
                            Package (0x03)
                            {
                                0x10, 
                                0x14, 
                                0x18
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-data-port-type", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-grouping-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-simplified-channelprepare-sm", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-min-channel-number", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-channel-number", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-channel-combination-list", 
                            Package (0x01)
                            {
                                0x03
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-modes-supported", 
                            0x0F
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-async-buffer", 
                            0x08
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-encoding-type", 
                            One
                        }
                    }
                })
                Name (DP5S, Package (0x02)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x0A)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-port-wordlength-configs", 
                            Package (0x03)
                            {
                                0x10, 
                                0x14, 
                                0x18
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-data-port-type", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-grouping-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-simplified-channelprepare-sm", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-min-channel-number", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-channel-number", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-channel-combination-list", 
                            Package (0x01)
                            {
                                0x03
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-modes-supported", 
                            0x0F
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-async-buffer", 
                            0x08
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-encoding-type", 
                            One
                        }
                    }
                })
                Name (DP6S, Package (0x02)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x0A)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-port-wordlength-configs", 
                            Package (0x03)
                            {
                                0x10, 
                                0x14, 
                                0x18
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-data-port-type", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-grouping-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-simplified-channelprepare-sm", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-min-channel-number", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-channel-number", 
                            0x03
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-channel-combination-list", 
                            Package (0x02)
                            {
                                0x03, 
                                0x0F
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-modes-supported", 
                            0x0F
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-async-buffer", 
                            0x08
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-encoding-type", 
                            One
                        }
                    }
                })
                Name (DP10, Package (0x02)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x0A)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-port-wordlength-configs", 
                            Package (0x03)
                            {
                                0x10, 
                                0x14, 
                                0x18
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-data-port-type", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-grouping-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-simplified-channelprepare-sm", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-min-channel-number", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-channel-number", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-channel-combination-list", 
                            Package (0x01)
                            {
                                0x03
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-modes-supported", 
                            0x0F
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-async-buffer", 
                            0x08
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-encoding-type", 
                            One
                        }
                    }
                })
                Device (AF01)
                {
                    Name (_ADR, One)  // _ADR: Address
                    Name (_DSD, Package (0x06)  // _DSD: Device-Specific Data
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x06)
                        {
                            Package (0x02)
                            {
                                "mipi-sdw-sw-interface-revision", 
                                0x00020001
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-function-topology-features", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdw-clockstopprepare-timeout", 
                                0x04E5
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x0000F000000301F2
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-list", 
                                Package (0x1C)
                                {
                                    One, 
                                    0x02, 
                                    0x4A, 
                                    0x03, 
                                    0x42, 
                                    0x05, 
                                    0x45, 
                                    0x46, 
                                    0x47, 
                                    0x40, 
                                    0x06, 
                                    0x07, 
                                    0x48, 
                                    0x41, 
                                    0x49, 
                                    0x12, 
                                    0x08, 
                                    0x09, 
                                    0x43, 
                                    0x0A, 
                                    0x0B, 
                                    0x44, 
                                    0x0C, 
                                    0x0D, 
                                    0x2A, 
                                    0x0F, 
                                    0x10, 
                                    0x11
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-list", 
                                Package (0x02)
                                {
                                    0x11, 
                                    0x12
                                }
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x2B)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C004"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x5-subproperties", 
                                "C005"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x6-subproperties", 
                                "C006"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x7-subproperties", 
                                "C007"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "C008"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C042"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C043"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C044"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2C-subproperties", 
                                "C02C"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2D-subproperties", 
                                "C02D"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2E-subproperties", 
                                "C02E"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2F-subproperties", 
                                "C02F"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x1-subproperties", 
                                "E001"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x2-subproperties", 
                                "E002"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x4A-subproperties", 
                                "E04A"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x3-subproperties", 
                                "E003"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x42-subproperties", 
                                "E042"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x5-subproperties", 
                                "E005"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x45-subproperties", 
                                "E045"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x46-subproperties", 
                                "E046"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x47-subproperties", 
                                "E047"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x40-subproperties", 
                                "E040"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x6-subproperties", 
                                "E006"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x7-subproperties", 
                                "E007"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x48-subproperties", 
                                "E048"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x41-subproperties", 
                                "E041"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x49-subproperties", 
                                "E049"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x12-subproperties", 
                                "E012"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x8-subproperties", 
                                "E008"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x9-subproperties", 
                                "E009"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x43-subproperties", 
                                "E043"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0xA-subproperties", 
                                "E00A"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0xB-subproperties", 
                                "E00B"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x44-subproperties", 
                                "E044"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0xC-subproperties", 
                                "E00C"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0xD-subproperties", 
                                "E00D"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x2A-subproperties", 
                                "E02A"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0xF-subproperties", 
                                "E00F"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x10-subproperties", 
                                "E010"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x11-subproperties", 
                                "E011"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-function-expansion-subproperties", 
                                "EXT0"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x11-subproperties", 
                                "CL11"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x12-subproperties", 
                                "CL12"
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-function-initialization-table", 
                                "BUF0"
                            }
                        }
                    })
                    Name (BUF0, Buffer (0x0203)
                    {
                        /* 0000 */  0x31, 0x20, 0xF0, 0x05, 0x80, 0x31, 0x00, 0xF0,  // 1 ...1..
                        /* 0008 */  0x05, 0x00, 0x0A, 0x20, 0x10, 0x00, 0xE0, 0x0A,  // ... ....
                        /* 0010 */  0x00, 0x10, 0x00, 0x00, 0x31, 0x20, 0xF0, 0x05,  // ....1 ..
                        /* 0018 */  0x80, 0x31, 0x00, 0xF0, 0x05, 0x07, 0x04, 0x20,  // .1..... 
                        /* 0020 */  0xA0, 0x00, 0xAE, 0x04, 0x00, 0xA0, 0x00, 0x05,  // ........
                        /* 0028 */  0x44, 0x20, 0xF0, 0x05, 0x60, 0x44, 0x00, 0xF0,  // D ..`D..
                        /* 0030 */  0x05, 0x48, 0x0D, 0x20, 0x10, 0x06, 0x80, 0x0D,  // .H. ....
                        /* 0038 */  0x00, 0x10, 0x06, 0x11, 0x1A, 0x20, 0x10, 0x06,  // ..... ..
                        /* 0040 */  0xCF, 0x1A, 0x00, 0x10, 0x06, 0x00, 0x1B, 0x20,  // ....... 
                        /* 0048 */  0x10, 0x06, 0x00, 0x1B, 0x00, 0x10, 0x06, 0x0F,  // ........
                        /* 0050 */  0x18, 0x20, 0x10, 0x06, 0x11, 0x18, 0x00, 0x10,  // . ......
                        /* 0058 */  0x06, 0x00, 0x1C, 0x20, 0x10, 0x06, 0x0C, 0x1C,  // ... ....
                        /* 0060 */  0x00, 0x10, 0x06, 0x12, 0x07, 0x20, 0x90, 0x00,  // ..... ..
                        /* 0068 */  0xC0, 0x07, 0x00, 0x90, 0x00, 0x04, 0x00, 0x20,  // ....... 
                        /* 0070 */  0x00, 0x04, 0x0B, 0x00, 0x00, 0x00, 0x02, 0x00,  // ........
                        /* 0078 */  0x00, 0x20, 0x00, 0x04, 0x0B, 0x00, 0x00, 0x00,  // . ......
                        /* 0080 */  0x04, 0x40, 0x45, 0x20, 0xF0, 0x05, 0x33, 0x45,  // .@E ..3E
                        /* 0088 */  0x00, 0xF0, 0x05, 0x3B, 0x1B, 0x20, 0xC0, 0x00,  // ...;. ..
                        /* 0090 */  0x55, 0x1B, 0x00, 0xC0, 0x00, 0x22, 0x05, 0x20,  // U....". 
                        /* 0098 */  0xC0, 0x00, 0x45, 0x05, 0x00, 0xC0, 0x00, 0x40,  // ..E....@
                        /* 00A0 */  0x08, 0x20, 0xC0, 0x00, 0xA1, 0x08, 0x00, 0xC0,  // . ......
                        /* 00A8 */  0x00, 0x07, 0x17, 0x20, 0xB1, 0x05, 0x18, 0x17,  // ... ....
                        /* 00B0 */  0x00, 0xB1, 0x05, 0x0F, 0x24, 0x20, 0xC0, 0x00,  // ....$ ..
                        /* 00B8 */  0x44, 0x24, 0x00, 0xC0, 0x00, 0x00, 0x45, 0x20,  // D$....E 
                        /* 00C0 */  0xF0, 0x05, 0x3B, 0x45, 0x00, 0xF0, 0x05, 0x3B,  // ..;E...;
                        /* 00C8 */  0x00, 0x24, 0x31, 0x00, 0x30, 0x00, 0x04, 0x31,  // .$1.0..1
                        /* 00D0 */  0x00, 0x43, 0x45, 0x20, 0xF0, 0x05, 0x3F, 0x45,  // .CE ..?E
                        /* 00D8 */  0x00, 0xF0, 0x05, 0x3B, 0x01, 0x24, 0x31, 0x00,  // ...;.$1.
                        /* 00E0 */  0x30, 0x01, 0x04, 0x31, 0x00, 0x00, 0x02, 0x24,  // 0..1...$
                        /* 00E8 */  0x31, 0x00, 0x1B, 0x02, 0x04, 0x31, 0x00, 0x00,  // 1....1..
                        /* 00F0 */  0x00, 0x23, 0x31, 0x00, 0x00, 0x00, 0x03, 0x31,  // .#1....1
                        /* 00F8 */  0x00, 0x0C, 0x01, 0x23, 0x31, 0x00, 0x30, 0x01,  // ...#1.0.
                        /* 0100 */  0x03, 0x31, 0x00, 0x00, 0x02, 0x23, 0x31, 0x00,  // .1...#1.
                        /* 0108 */  0x1B, 0x02, 0x03, 0x31, 0x00, 0x00, 0x48, 0x20,  // ...1..H 
                        /* 0110 */  0xF0, 0x05, 0x00, 0x48, 0x00, 0xF0, 0x05, 0x08,  // ...H....
                        /* 0118 */  0x02, 0x20, 0x40, 0x00, 0x55, 0x02, 0x00, 0x40,  // . @.U..@
                        /* 0120 */  0x00, 0xFF, 0x03, 0x20, 0x40, 0x00, 0xCC, 0x03,  // ... @...
                        /* 0128 */  0x00, 0x40, 0x00, 0x00, 0x07, 0x20, 0x10, 0x00,  // .@... ..
                        /* 0130 */  0x66, 0x07, 0x00, 0x10, 0x00, 0x77, 0x0B, 0x20,  // f....w. 
                        /* 0138 */  0x10, 0x00, 0x76, 0x0B, 0x00, 0x10, 0x00, 0x00,  // ..v.....
                        /* 0140 */  0x00, 0x20, 0x91, 0x00, 0x00, 0x00, 0x00, 0x91,  // . ......
                        /* 0148 */  0x00, 0xA1, 0x44, 0x20, 0xF0, 0x05, 0x60, 0x44,  // ..D ..`D
                        /* 0150 */  0x00, 0xF0, 0x05, 0x48, 0x59, 0x22, 0x60, 0x40,  // ...HY"`@
                        /* 0158 */  0x0A, 0x59, 0x02, 0x60, 0x40, 0x00, 0x5A, 0x22,  // .Y.`@.Z"
                        /* 0160 */  0x60, 0x40, 0x0A, 0x5A, 0x02, 0x60, 0x40, 0x00,  // `@.Z.`@.
                        /* 0168 */  0x05, 0x20, 0xF0, 0x00, 0x00, 0x05, 0x00, 0xF0,  // . ......
                        /* 0170 */  0x00, 0x2A, 0x59, 0x25, 0x40, 0x40, 0x0A, 0x59,  // .*Y%@@.Y
                        /* 0178 */  0x05, 0x40, 0x40, 0x00, 0x5A, 0x25, 0x40, 0x40,  // .@@.Z%@@
                        /* 0180 */  0x0A, 0x5A, 0x05, 0x40, 0x40, 0x00, 0x2D, 0x20,  // .Z.@@.- 
                        /* 0188 */  0x10, 0x06, 0x12, 0x2D, 0x00, 0x10, 0x06, 0x34,  // ...-...4
                        /* 0190 */  0x2E, 0x20, 0x10, 0x06, 0x35, 0x2E, 0x00, 0x10,  // . ..5...
                        /* 0198 */  0x06, 0x12, 0x2C, 0x20, 0x10, 0x06, 0x40, 0x2C,  // .., ..@,
                        /* 01A0 */  0x00, 0x10, 0x06, 0x40, 0x2F, 0x20, 0x10, 0x06,  // ...@/ ..
                        /* 01A8 */  0x12, 0x2F, 0x00, 0x10, 0x06, 0x01, 0x58, 0x2F,  // ./....X/
                        /* 01B0 */  0x00, 0x00, 0x01, 0x59, 0x2F, 0x00, 0x00, 0x01,  // ...Y/...
                        /* 01B8 */  0x44, 0x20, 0xF0, 0x05, 0x60, 0x44, 0x00, 0xF0,  // D ..`D..
                        /* 01C0 */  0x05, 0x40, 0x01, 0x20, 0x91, 0x00, 0x12, 0x01,  // .@. ....
                        /* 01C8 */  0x00, 0x91, 0x00, 0x56, 0x02, 0x20, 0x91, 0x00,  // ...V. ..
                        /* 01D0 */  0x00, 0x02, 0x00, 0x91, 0x00, 0x00, 0x03, 0x20,  // ....... 
                        /* 01D8 */  0x91, 0x00, 0x00, 0x03, 0x00, 0x91, 0x00, 0x00,  // ........
                        /* 01E0 */  0x04, 0x20, 0x90, 0x00, 0x77, 0x04, 0x00, 0x90,  // . ..w...
                        /* 01E8 */  0x00, 0x78, 0x02, 0x02, 0x91, 0x00, 0xE4, 0x02,  // .x......
                        /* 01F0 */  0x20, 0x80, 0x00, 0xCC, 0x02, 0x00, 0x80, 0x00,  //  .......
                        /* 01F8 */  0x04, 0x01, 0x20, 0xB0, 0x00, 0x00, 0x01, 0x00,  // .. .....
                        /* 0200 */  0xB0, 0x00, 0x00                                 // ...
                    })
                    Name (C042, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }
                    })
                    Name (C043, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-interrupt-position", 
                                0x03
                            }
                        }
                    })
                    Name (C044, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x04
                            }
                        }
                    })
                    Name (C02C, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x025D
                            }
                        }
                    })
                    Name (C02D, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x0721
                            }
                        }
                    })
                    Name (C02E, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }
                    })
                    Name (C02F, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x10
                            }
                        }
                    })
                    Name (C004, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x10
                            }
                        }
                    })
                    Name (C005, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x06
                            }
                        }
                    })
                    Name (C006, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x025D
                            }
                        }
                    })
                    Name (C007, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x0721
                            }
                        }
                    })
                    Name (C008, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }
                    })
                    Name (E001, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0B
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CS 41"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cs-type", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010000
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C110"
                            }
                        }
                    })
                    Name (C110, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUF1"
                            }
                        }
                    })
                    Name (BUF1, Buffer (0x0C)
                    {
                        /* 0000 */  0x02, 0x00, 0x01, 0x00, 0x0B, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x00, 0x77, 0x01, 0x00                           // .w..
                    })
                    Name (E002, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "IT 41"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0101
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00030110
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C204"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "LC00"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C210"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C211"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-clock-connection", 
                                "E001"
                            }
                        }
                    })
                    Name (LC00, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C204, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "USG1"
                            }
                        }
                    })
                    Name (USG1, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0xCC, 0x01, 0x00, 0x00, 0x00, 0x77, 0x01, 0x00,  // .....w..
                        /* 0010 */  0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (C210, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "CLM1"
                            }
                        }
                    })
                    Name (CLM1, Buffer (0x0C)
                    {
                        /* 0000 */  0x02, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x11, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C211, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "DPS1"
                            }
                        }
                    })
                    Name (DPS1, Buffer (0x0104)
                    {
                        /* 0000 */  0x10, 0x00, 0x04, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x01, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0020 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0028 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0030 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0038 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0040 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0048 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0050 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0058 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0060 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0068 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0070 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0078 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0080 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0088 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0090 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0098 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0100 */  0xFF, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (E04A, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x22
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "MFPU 41"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E002"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C4A1"
                            }
                        }
                    })
                    Name (C4A1, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }
                    })
                    Name (E003, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0A
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "XU 42"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-interrupt-position", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x42
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E042"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C301"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x6-subproperties", 
                                "LC00"
                            }
                        }
                    })
                    Name (C301, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }
                    })
                    Name (E042, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "MU 35"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x42
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x06
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E04A"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-2", 
                                "E041"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C421"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x6-subproperties", 
                                "LC00"
                            }
                        }
                    })
                    Name (C421, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x0B)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0xFF
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-0-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-1-dc-value", 
                                0x8000
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-2-dc-value", 
                                0x8000
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-3-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-4-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-5-dc-value", 
                                0x8000
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-6-dc-value", 
                                0x8000
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-7-dc-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "MUR1"
                            }
                        }
                    })
                    Name (MUR1, Buffer (0x10)
                    {
                        /* 0000 */  0x03, 0x00, 0x01, 0x00, 0x00, 0x80, 0x00, 0x00,  // ........
                        /* 0008 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00   // ........
                    })
                    Name (E005, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x07
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "FU 41"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010006
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E003"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C501"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C502"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "LC00"
                            }
                        }
                    })
                    Name (C501, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-default-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }
                    })
                    Name (C502, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-default-value", 
                                0xE61A
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUF3"
                            }
                        }
                    })
                    Name (BUF3, Buffer (0x10)
                    {
                        /* 0000 */  0x03, 0x00, 0x01, 0x00, 0xC0, 0xBE, 0x00, 0x00,  // ........
                        /* 0008 */  0x00, 0x00, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x00   // ........
                    })
                    Name (E045, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "SU 43"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E005"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C451"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "LC00"
                            }
                        }
                    })
                    Name (C451, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x10
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "SUP1"
                            }
                        }
                    })
                    Name (SUP1, Buffer (0x0C)
                    {
                        /* 0000 */  0x01, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x01, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (E046, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "SU 44"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E005"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C461"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "LC00"
                            }
                        }
                    })
                    Name (C461, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x10
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "SUP1"
                            }
                        }
                    })
                    Name (E047, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "SU 45"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E005"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C471"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "LC00"
                            }
                        }
                    })
                    Name (C471, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x10
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "SUP1"
                            }
                        }
                    })
                    Name (E040, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x06)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x11
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "PDE 47"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-managed-list", 
                                Package (0x03)
                                {
                                    0x06, 
                                    0x07, 
                                    0x48
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-typical-delay", 
                                Package (0x15)
                                {
                                    0x03, 
                                    Zero, 
                                    0x0005DC00, 
                                    Zero, 
                                    0x03, 
                                    0x0005DC00, 
                                    0x02, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    0x02, 
                                    Zero, 
                                    One, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    One, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    Zero
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-max-delay", 
                                Package (0x15)
                                {
                                    0x03, 
                                    Zero, 
                                    0x0007A120, 
                                    Zero, 
                                    0x03, 
                                    0x0007A120, 
                                    0x02, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    0x02, 
                                    Zero, 
                                    One, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    One, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    Zero
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010002
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "RP40"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "AP40"
                            }
                        }
                    })
                    Name (RP40, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "PDER"
                            }
                        }
                    })
                    Name (PDER, Buffer (0x0C)
                    {
                        /* 0000 */  0x01, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x03, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (AP40, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (E006, Package (0x06)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x08)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "OT 43"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x06C0
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-reference-number", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x0110
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-transducer-count", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-connector-type", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E045"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C604"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "LC00"
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-terminal-reference-description", 
                                "TRD1"
                            }
                        }
                    })
                    Name (TRD1, Buffer (0x0A)
                    {
                        /* 0000 */  0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00,  // ........
                        /* 0008 */  0x00, 0x00                                       // ..
                    })
                    Name (C604, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "USG3"
                            }
                        }
                    })
                    Name (USG3, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x9A, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (E007, Package (0x06)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x08)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "OT 44"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0690
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-reference-number", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x0110
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-transducer-count", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-connector-type", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E046"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C704"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "LC00"
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-terminal-reference-description", 
                                "TRD1"
                            }
                        }
                    })
                    Name (C704, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "USG3"
                            }
                        }
                    })
                    Name (E048, Package (0x06)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x08)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "OT 45"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x06D0
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-reference-number", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x0110
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-transducer-count", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-connector-type", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E047"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C484"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "LC00"
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-terminal-reference-description", 
                                "TRD1"
                            }
                        }
                    })
                    Name (C484, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "USG3"
                            }
                        }
                    })
                    Name (E049, Package (0x06)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x12
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "GE 35"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-ge-managed-terminal-reference-number", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-ge-default-selectedmode", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x06
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "GE01"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "GE02"
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-ge-selectedmode-controls-affected", 
                                "BUF4"
                            }
                        }
                    })
                    Name (BUF4, Buffer (0xF1)
                    {
                        /* 0000 */  0x08, 0x00, 0x04, 0x0C, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x00, 0x00, 0x45, 0x01, 0x00, 0x00, 0x00, 0x00,  // ..E.....
                        /* 0010 */  0x00, 0x46, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,  // .F......
                        /* 0018 */  0x47, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,  // G.......
                        /* 0020 */  0x04, 0x0C, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0028 */  0x45, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46,  // E......F
                        /* 0030 */  0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x47, 0x01,  // ......G.
                        /* 0038 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x04, 0x0C,  // ........
                        /* 0040 */  0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x45, 0x01,  // ......E.
                        /* 0048 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x46, 0x01, 0x00,  // .....F..
                        /* 0050 */  0x00, 0x00, 0x00, 0x00, 0x47, 0x01, 0x00, 0x00,  // ....G...
                        /* 0058 */  0x00, 0x00, 0x00, 0x03, 0x04, 0x0C, 0x01, 0x00,  // ........
                        /* 0060 */  0x00, 0x00, 0x00, 0x00, 0x45, 0x01, 0x00, 0x01,  // ....E...
                        /* 0068 */  0x00, 0x00, 0x00, 0x46, 0x01, 0x00, 0x00, 0x00,  // ...F....
                        /* 0070 */  0x00, 0x00, 0x47, 0x01, 0x00, 0x00, 0x00, 0x00,  // ..G.....
                        /* 0078 */  0x00, 0x04, 0x04, 0x0C, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0080 */  0x00, 0x00, 0x45, 0x01, 0x00, 0x00, 0x00, 0x00,  // ..E.....
                        /* 0088 */  0x00, 0x46, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // .F......
                        /* 0090 */  0x47, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05,  // G.......
                        /* 0098 */  0x04, 0x0C, 0x01, 0x00, 0x03, 0x00, 0x00, 0x00,  // ........
                        /* 00A0 */  0x45, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46,  // E......F
                        /* 00A8 */  0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x47, 0x01,  // ......G.
                        /* 00B0 */  0x00, 0x01, 0x00, 0x00, 0x00, 0x06, 0x04, 0x0C,  // ........
                        /* 00B8 */  0x01, 0x00, 0x01, 0x00, 0x00, 0x00, 0x45, 0x01,  // ......E.
                        /* 00C0 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x46, 0x01, 0x00,  // .....F..
                        /* 00C8 */  0x00, 0x00, 0x00, 0x00, 0x47, 0x01, 0x00, 0x00,  // ....G...
                        /* 00D0 */  0x00, 0x00, 0x00, 0x07, 0x04, 0x0C, 0x01, 0x00,  // ........
                        /* 00D8 */  0x02, 0x00, 0x00, 0x00, 0x45, 0x01, 0x00, 0x00,  // ....E...
                        /* 00E0 */  0x00, 0x00, 0x00, 0x46, 0x01, 0x00, 0x00, 0x00,  // ...F....
                        /* 00E8 */  0x00, 0x00, 0x47, 0x01, 0x00, 0x00, 0x00, 0x00,  // ..G.....
                        /* 00F0 */  0x00                                             // .
                    })
                    Name (GE01, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "GES1"
                            }
                        }
                    })
                    Name (GES1, Buffer (0x2C)
                    {
                        /* 0000 */  0x02, 0x00, 0x05, 0x00, 0x03, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0xC0, 0x06, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0x90, 0x06, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0xD0, 0x06, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00,  // ........
                        /* 0020 */  0xA0, 0x06, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00,  // ........
                        /* 0028 */  0x80, 0x06, 0x00, 0x00                           // ....
                    })
                    Name (GE02, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-interrupt-position", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (E041, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x07
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "FU 35"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010006
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E00C"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C411"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C412"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "LC00"
                            }
                        }
                    })
                    Name (C411, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-fixed-value", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }
                    })
                    Name (C412, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-fixed-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUF5"
                            }
                        }
                    })
                    Name (BUF5, Buffer (0x10)
                    {
                        /* 0000 */  0x03, 0x00, 0x01, 0x00, 0x00, 0xEF, 0x00, 0x00,  // ........
                        /* 0008 */  0x00, 0x18, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x00   // ........
                    })
                    Name (E012, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x06)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x11
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "PDE 34"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-managed-list", 
                                Package (0x03)
                                {
                                    0x08, 
                                    0x09, 
                                    0x43
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-typical-delay", 
                                Package (0x15)
                                {
                                    0x03, 
                                    Zero, 
                                    0x0005DC00, 
                                    Zero, 
                                    0x03, 
                                    0x0005DC00, 
                                    0x02, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    0x02, 
                                    Zero, 
                                    One, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    One, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    Zero
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-max-delay", 
                                Package (0x15)
                                {
                                    0x03, 
                                    Zero, 
                                    0x0007A120, 
                                    Zero, 
                                    0x03, 
                                    0x0007A120, 
                                    0x02, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    0x02, 
                                    Zero, 
                                    One, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    One, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    Zero
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010002
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "RP12"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "AP12"
                            }
                        }
                    })
                    Name (RP12, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "PDER"
                            }
                        }
                    })
                    Name (AP12, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (E008, Package (0x06)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x07)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "IT 31"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x06A0
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-reference-number", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010110
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-transducer-count", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-connector-type", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C804"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "LC00"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C810"
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-terminal-reference-description", 
                                "TRD1"
                            }
                        }
                    })
                    Name (C804, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "USG3"
                            }
                        }
                    })
                    Name (C810, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "CLM1"
                            }
                        }
                    })
                    Name (E009, Package (0x06)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x07)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "IT 32"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0680
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-reference-number", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010110
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-transducer-count", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-connector-type", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C904"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "LC00"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C910"
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-terminal-reference-description", 
                                "TRD1"
                            }
                        }
                    })
                    Name (C904, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "USG3"
                            }
                        }
                    })
                    Name (C910, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "CLM1"
                            }
                        }
                    })
                    Name (E043, Package (0x06)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x07)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "IT 33"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x06D0
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-reference-number", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010110
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-transducer-count", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-connector-type", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C430"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "LC00"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C431"
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-terminal-reference-description", 
                                "TRD1"
                            }
                        }
                    })
                    Name (C430, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "USG3"
                            }
                        }
                    })
                    Name (C431, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "CLM2"
                            }
                        }
                    })
                    Name (CLM2, Buffer (0x0C)
                    {
                        /* 0000 */  0x02, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x12, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (E00A, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x07
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "FU 31"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010800
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E008"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0xB-subproperties", 
                                "CA0B"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "LC00"
                            }
                        }
                    })
                    Name (CA0B, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x08
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }
                    })
                    Name (E00B, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x07
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "FU 32"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010800
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E009"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0xB-subproperties", 
                                "CB0B"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "LC00"
                            }
                        }
                    })
                    Name (CB0B, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x08
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }
                    })
                    Name (E044, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x07
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "FU 33"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010800
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E043"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0xB-subproperties", 
                                "C44B"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "LC00"
                            }
                        }
                    })
                    Name (C44B, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x08
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }
                    })
                    Name (E00C, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "SU 35"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x0E
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E00A"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-2", 
                                "E00B"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-3", 
                                "E044"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "CC01"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "LC00"
                            }
                        }
                    })
                    Name (CC01, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x10
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "SUP3"
                            }
                        }
                    })
                    Name (SUP3, Buffer (0x14)
                    {
                        /* 0000 */  0x01, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0x03, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (E00D, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0A
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "XU 36"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x42
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E00C"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "CD01"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x6-subproperties", 
                                "LC00"
                            }
                        }
                    })
                    Name (CD01, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }
                    })
                    Name (E02A, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x22
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "MFPU 36"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E00d"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C2A1"
                            }
                        }
                    })
                    Name (C2A1, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }
                    })
                    Name (E00F, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x07
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "FU 36"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010006
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E02A"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "CF01"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "CF02"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "LC00"
                            }
                        }
                    })
                    Name (CF01, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-default-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }
                    })
                    Name (CF02, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-default-value", 
                                0x1400
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUF5"
                            }
                        }
                    })
                    Name (E010, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "OT 36"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0101
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00020110
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E00F"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-clock-connection", 
                                "E011"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C100"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "LC00"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C101"
                            }
                        }
                    })
                    Name (C100, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "USG2"
                            }
                        }
                    })
                    Name (USG2, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x9A, 0x01, 0x00, 0x00, 0x80, 0xBB, 0x00, 0x00,  // ........
                        /* 0010 */  0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (C101, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "DPS2"
                            }
                        }
                    })
                    Name (DPS2, Buffer (0x0104)
                    {
                        /* 0000 */  0x10, 0x00, 0x04, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x02, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0020 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0028 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0030 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0038 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0040 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0048 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0050 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0058 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0060 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0068 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0070 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0078 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0080 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0088 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0090 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0098 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0100 */  0xFF, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (E011, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0B
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CS 36"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cs-type", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010000
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C111"
                            }
                        }
                    })
                    Name (C111, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUF7"
                            }
                        }
                    })
                    Name (BUF7, Buffer (0x0C)
                    {
                        /* 0000 */  0x02, 0x00, 0x01, 0x00, 0x09, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x80, 0xBB, 0x00, 0x00                           // ....
                    })
                    Name (EXT0, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-function-expansion-subsystem-id", 
                                0x1234
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-function-expansion-subsystem-revision-id", 
                                0x1234
                            }, 

                            Package (0x02)
                            {
                                "realtek-ge-supported-terminals", 
                                Package (0x05)
                                {
                                    Zero, 
                                    0x06A0, 
                                    0x06D0, 
                                    0x0690, 
                                    0x06C0
                                }
                            }
                        }
                    })
                    Name (CL11, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH11"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH12"
                            }
                        }
                    })
                    Name (CL12, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH13"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH13"
                            }
                        }
                    })
                    Name (CH11, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x02
                            }
                        }
                    })
                    Name (CH12, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x03
                            }
                        }
                    })
                    Name (CH13, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                One
                            }
                        }
                    })
                }

                Device (AF02)
                {
                    Name (_ADR, 0x02)  // _ADR: Address
                    Name (_DSD, Package (0x06)  // _DSD: Device-Specific Data
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x07)
                        {
                            Package (0x02)
                            {
                                "mipi-sdw-sw-interface-revision", 
                                0x00020001
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdw-clockstopprepare-timeout", 
                                0x04E5
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x0000F000000301F2
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-function-topology-features", 
                                0x04020000
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-list", 
                                Package (0x13)
                                {
                                    0x13, 
                                    0x12, 
                                    0x14, 
                                    0x2A, 
                                    0x18, 
                                    0x26, 
                                    0x15, 
                                    0x1C, 
                                    0x16, 
                                    0x1D, 
                                    0x1E, 
                                    0x1F, 
                                    0x20, 
                                    0x17, 
                                    0x6A, 
                                    0x1A, 
                                    0x19, 
                                    0x6B, 
                                    0x1B
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-list", 
                                Package (0x13)
                                {
                                    0x11, 
                                    0x12, 
                                    0x13, 
                                    0x14, 
                                    0x21, 
                                    0x22, 
                                    0x23, 
                                    0x24, 
                                    0x31, 
                                    0x32, 
                                    0x33, 
                                    0x34, 
                                    0x41, 
                                    0x42, 
                                    0x43, 
                                    0x44, 
                                    0x51, 
                                    0x52, 
                                    0x53
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-behavior-set-id-list", 
                                Package (0x02)
                                {
                                    One, 
                                    0x02
                                }
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x35)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C004"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x5-subproperties", 
                                "C005"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x6-subproperties", 
                                "C006"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x7-subproperties", 
                                "C007"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "C008"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C042"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C043"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C044"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2C-subproperties", 
                                "C02C"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2D-subproperties", 
                                "C02D"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2E-subproperties", 
                                "C02E"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2F-subproperties", 
                                "C02F"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x13-subproperties", 
                                "E013"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x12-subproperties", 
                                "E012"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x14-subproperties", 
                                "E014"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x18-subproperties", 
                                "E018"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x15-subproperties", 
                                "E015"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x16-subproperties", 
                                "E016"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x17-subproperties", 
                                "E017"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x19-subproperties", 
                                "E019"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x1A-subproperties", 
                                "E01A"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x1B-subproperties", 
                                "E01B"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x1C-subproperties", 
                                "E01C"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x1D-subproperties", 
                                "E01D"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x1E-subproperties", 
                                "E01E"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x1F-subproperties", 
                                "E01F"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x20-subproperties", 
                                "E020"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x6A-subproperties", 
                                "E06A"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x6B-subproperties", 
                                "E06B"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x26-subproperties", 
                                "E026"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x2A-subproperties", 
                                "E02A"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-function-expansion-subproperties", 
                                "EXT0"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x11-subproperties", 
                                "CL11"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x12-subproperties", 
                                "CL12"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x13-subproperties", 
                                "CL13"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x14-subproperties", 
                                "CL14"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x21-subproperties", 
                                "CL21"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x22-subproperties", 
                                "CL22"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x23-subproperties", 
                                "CL23"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x24-subproperties", 
                                "CL24"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x31-subproperties", 
                                "CL31"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x32-subproperties", 
                                "CL32"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x33-subproperties", 
                                "CL33"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x34-subproperties", 
                                "CL34"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x41-subproperties", 
                                "CL41"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x42-subproperties", 
                                "CL42"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x43-subproperties", 
                                "CL43"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x44-subproperties", 
                                "CL44"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x51-subproperties", 
                                "CL51"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x52-subproperties", 
                                "CL52"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x53-subproperties", 
                                "CL53"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-behavior-set-id-0x1-subproperties", 
                                "BSP1"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-behavior-set-id-0x2-subproperties", 
                                "BSP2"
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-function-initialization-table", 
                                "BUF0"
                            }
                        }
                    })
                    Name (BUF0, Buffer (0xAF)
                    {
                        /* 0000 */  0x31, 0x20, 0xF0, 0x05, 0x80, 0x31, 0x00, 0xF0,  // 1 ...1..
                        /* 0008 */  0x05, 0x00, 0x0A, 0x20, 0x10, 0x00, 0xE0, 0x0A,  // ... ....
                        /* 0010 */  0x00, 0x10, 0x00, 0x00, 0x31, 0x20, 0xF0, 0x05,  // ....1 ..
                        /* 0018 */  0x80, 0x31, 0x00, 0xF0, 0x05, 0x07, 0x5A, 0x20,  // .1....Z 
                        /* 0020 */  0x10, 0x06, 0x2A, 0x5A, 0x00, 0x10, 0x06, 0x2A,  // ..*Z...*
                        /* 0028 */  0x5B, 0x20, 0x10, 0x06, 0x2A, 0x5B, 0x00, 0x10,  // [ ..*[..
                        /* 0030 */  0x06, 0x00, 0x54, 0x20, 0x10, 0x06, 0x2A, 0x54,  // ..T ..*T
                        /* 0038 */  0x00, 0x10, 0x06, 0x2A, 0x53, 0x20, 0x10, 0x06,  // ...*S ..
                        /* 0040 */  0x26, 0x53, 0x00, 0x10, 0x06, 0x26, 0x57, 0x20,  // &S...&W 
                        /* 0048 */  0x10, 0x06, 0x1E, 0x57, 0x00, 0x10, 0x06, 0x00,  // ...W....
                        /* 0050 */  0x55, 0x20, 0x10, 0x06, 0x15, 0x55, 0x00, 0x10,  // U ...U..
                        /* 0058 */  0x06, 0x15, 0x6A, 0x20, 0x10, 0x06, 0x03, 0x6A,  // ..j ...j
                        /* 0060 */  0x00, 0x10, 0x06, 0x04, 0x6D, 0x20, 0x10, 0x06,  // ....m ..
                        /* 0068 */  0x03, 0x6D, 0x00, 0x10, 0x06, 0x04, 0x05, 0x20,  // .m..... 
                        /* 0070 */  0x10, 0x06, 0x00, 0x05, 0x00, 0x10, 0x06, 0x00,  // ........
                        /* 0078 */  0x00, 0x13, 0x98, 0x40, 0x01, 0x09, 0x20, 0x91,  // ...@.. .
                        /* 0080 */  0x05, 0x2E, 0x09, 0x00, 0x91, 0x05, 0x01, 0x00,  // ........
                        /* 0088 */  0x20, 0x00, 0x04, 0x0B, 0x00, 0x00, 0x00, 0x02,  //  .......
                        /* 0090 */  0x00, 0x00, 0x20, 0x00, 0x04, 0x0B, 0x00, 0x00,  // .. .....
                        /* 0098 */  0x00, 0x04, 0x40, 0x5C, 0x2F, 0x00, 0x00, 0x01,  // ..@\/...
                        /* 00A0 */  0x80, 0x0C, 0x88, 0x40, 0x11, 0x01, 0x20, 0x71,  // ...@.. q
                        /* 00A8 */  0x00, 0x00, 0x01, 0x00, 0x71, 0x00, 0xA1         // ....q..
                    })
                    Name (C042, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }
                    })
                    Name (C043, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-interrupt-position", 
                                0x13
                            }
                        }
                    })
                    Name (C044, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x04
                            }
                        }
                    })
                    Name (C02C, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x025D
                            }
                        }
                    })
                    Name (C02D, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x0721
                            }
                        }
                    })
                    Name (C02E, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }
                    })
                    Name (C02F, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x10
                            }
                        }
                    })
                    Name (C004, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x10
                            }
                        }
                    })
                    Name (C005, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x03
                            }
                        }
                    })
                    Name (C006, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x025D
                            }
                        }
                    })
                    Name (C007, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x0721
                            }
                        }
                    })
                    Name (C008, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }
                    })
                    Name (E013, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0B
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CS 11"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cs-type", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x04
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C132"
                            }
                        }
                    })
                    Name (C132, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-interrupt-position", 
                                0x12
                            }
                        }
                    })
                    Name (E012, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0B
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CS 18"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cs-type", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x04
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C122"
                            }
                        }
                    })
                    Name (C122, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-interrupt-position", 
                                0x11
                            }
                        }
                    })
                    Name (E014, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0C
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CX 11"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x06
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E013"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-2", 
                                "E012"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C141"
                            }
                        }
                    })
                    Name (C141, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }
                    })
                    Name (E02A, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x06)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x11
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "PDE 11"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-managed-list", 
                                Package (0x02)
                                {
                                    0x13, 
                                    0x26
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-typical-delay", 
                                Package (0x15)
                                {
                                    0x03, 
                                    Zero, 
                                    0x0002EE00, 
                                    Zero, 
                                    0x03, 
                                    0x0002EE00, 
                                    0x02, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    0x02, 
                                    Zero, 
                                    One, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    One, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    Zero
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-max-delay", 
                                Package (0x15)
                                {
                                    0x03, 
                                    Zero, 
                                    0x000493E0, 
                                    Zero, 
                                    0x03, 
                                    0x000493E0, 
                                    0x02, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    0x02, 
                                    Zero, 
                                    One, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    One, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    Zero
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010002
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "RP2A"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "AP2A"
                            }
                        }
                    })
                    Name (RP2A, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "PDER"
                            }
                        }
                    })
                    Name (PDER, Buffer (0x0C)
                    {
                        /* 0000 */  0x01, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x03, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (AP2A, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (E018, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x06)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x11
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "PDE 18"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-managed-list", 
                                Package (0x01)
                                {
                                    0x12
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-typical-delay", 
                                Package (0x15)
                                {
                                    0x03, 
                                    Zero, 
                                    0x0002EE00, 
                                    Zero, 
                                    0x03, 
                                    0x0002EE00, 
                                    0x02, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    0x02, 
                                    Zero, 
                                    One, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    One, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    Zero
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-max-delay", 
                                Package (0x15)
                                {
                                    0x03, 
                                    Zero, 
                                    0x000493E0, 
                                    Zero, 
                                    0x03, 
                                    0x000493E0, 
                                    0x02, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    0x02, 
                                    Zero, 
                                    One, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    One, 
                                    Zero, 
                                    Zero, 
                                    Zero, 
                                    Zero
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010002
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "RP18"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "AP18"
                            }
                        }
                    })
                    Name (RP18, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "PDER"
                            }
                        }
                    })
                    Name (AP18, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (E026, Package (0x06)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "IT 11"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0205
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010010
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-transducer-count", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-terminal-clock-connection", 
                                "E014"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C264"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C265"
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-microphone-array-geometry", 
                                "MGEO"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-microphone-array-snr", 
                                "MSNR"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-microphone-array-sensitivity", 
                                "MSNS"
                            }
                        }
                    })
                    Name (MGEO, Buffer (0x2A)
                    {
                        /* 0000 */  0x00, 0x01, 0x00, 0x00, 0x19, 0xD7, 0xE7, 0x28,  // .......(
                        /* 0008 */  0xEA, 0xDD, 0x16, 0x22, 0x64, 0x00, 0x20, 0x4E,  // ..."d. N
                        /* 0010 */  0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0xD8, 0xFF,  // ........
                        /* 0018 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0020 */  0x00, 0x00, 0x28, 0x00, 0x00, 0x00, 0x00, 0x00,  // ..(.....
                        /* 0028 */  0x00, 0x00                                       // ..
                    })
                    Name (MSNR, Buffer (0x0C)
                    {
                        /* 0000 */  0x00, 0x01, 0x02, 0x00, 0x00, 0x80, 0x40, 0x00,  // ......@.
                        /* 0008 */  0x00, 0x80, 0x40, 0x00                           // ..@.
                    })
                    Name (MSNS, Buffer (0x0C)
                    {
                        /* 0000 */  0x00, 0x01, 0x02, 0x00, 0x00, 0x00, 0xE6, 0xFF,  // ........
                        /* 0008 */  0x00, 0x00, 0xE6, 0xFF                           // ....
                    })
                    Name (C264, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "USG1"
                            }
                        }
                    })
                    Name (USG1, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0xAE, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (C265, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x02
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "CLM1"
                            }
                        }
                    })
                    Name (CLM1, Buffer (0x0C)
                    {
                        /* 0000 */  0x02, 0x00, 0x01, 0x00, 0x02, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x12, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (E015, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x07
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "FU 11"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x0800
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E026"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0xB-subproperties", 
                                "C15B"
                            }
                        }
                    })
                    Name (C15B, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x08
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }
                    })
                    Name (E01C, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x25
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "PPU 11"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010000
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E015"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C1C1"
                            }
                        }
                    })
                    Name (C1C1, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "PSM1"
                            }
                        }
                    })
                    Name (PSM1, Buffer (0x30)
                    {
                        /* 0000 */  0x0B, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x67, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // g.......
                        /* 0010 */  0x67, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // g.......
                        /* 0018 */  0x67, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // g.......
                        /* 0020 */  0x67, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // g.......
                        /* 0028 */  0x01, 0x00, 0x00, 0x00, 0x22, 0x00, 0x00, 0x00   // ...."...
                    })
                    Name (E016, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0A
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "XU 12"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E01C"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C161"
                            }
                        }
                    })
                    Name (C161, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }
                    })
                    Name (E01D, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x22
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "MFPU 113"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010032
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E016"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C1D1"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C1D2"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x5-subproperties", 
                                "C1D3"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C1D4"
                            }
                        }
                    })
                    Name (C1D1, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C1D2, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BMT2"
                            }
                        }
                    })
                    Name (C1D3, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BMT2"
                            }
                        }
                    })
                    Name (BMT2, Buffer (0x10)
                    {
                        /* 0000 */  0x03, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (BSP2, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-behavior-set-cbn-list", 
                                Package (0x01)
                                {
                                    0x752F
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-behavior-set-dbn-list", 
                                Package (0x01)
                                {
                                    0x0001387F
                                }
                            }
                        }
                    })
                    Name (C1D4, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x02
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "CLM2"
                            }
                        }
                    })
                    Name (CLM2, Buffer (0x0C)
                    {
                        /* 0000 */  0x02, 0x00, 0x01, 0x00, 0x02, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x32, 0x00, 0x00, 0x00                           // 2...
                    })
                    Name (E01E, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x07
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "FU 113"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010006
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E01D"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C1E1"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C1E2"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "LC00"
                            }
                        }
                    })
                    Name (C1E1, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-default-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }
                    })
                    Name (C1E2, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-default-value", 
                                0x1400
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUF1"
                            }
                        }
                    })
                    Name (BUF1, Buffer (0x10)
                    {
                        /* 0000 */  0x03, 0x00, 0x01, 0x00, 0x00, 0xEF, 0x00, 0x00,  // ........
                        /* 0008 */  0x00, 0x18, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x00   // ........
                    })
                    Name (LC00, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (E01F, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0B
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CS 113"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cs-type", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010000
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C1F1"
                            }
                        }
                    })
                    Name (C1F1, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUF2"
                            }
                        }
                    })
                    Name (BUF2, Buffer (0x0C)
                    {
                        /* 0000 */  0x02, 0x00, 0x01, 0x00, 0x09, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x80, 0xBB, 0x00, 0x00                           // ....
                    })
                    Name (E020, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "OT 113"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0181
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00020110
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E01E"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-clock-connection", 
                                "E01F"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C200"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "LC00"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C201"
                            }
                        }
                    })
                    Name (C200, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "USG2"
                            }
                        }
                    })
                    Name (USG2, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0xAE, 0x01, 0x00, 0x00, 0x80, 0xBB, 0x00, 0x00,  // ........
                        /* 0010 */  0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (C201, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "DPS1"
                            }
                        }
                    })
                    Name (DPS1, Buffer (0x0104)
                    {
                        /* 0000 */  0x10, 0x00, 0x04, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x06, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0020 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0028 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0030 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0038 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0040 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0048 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0050 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0058 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0060 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0068 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0070 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0078 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0080 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0088 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0090 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0098 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0100 */  0xFF, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (E017, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x20
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CRU 14"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010000
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E016"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C171"
                            }
                        }
                    })
                    Name (C171, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "CLM3"
                            }
                        }
                    })
                    Name (CLM3, Buffer (0x0C)
                    {
                        /* 0000 */  0x02, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x42, 0x00, 0x00, 0x00                           // B...
                    })
                    Name (E06A, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x07
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "FU 14"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010006
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E017"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C6A1"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C6A2"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "LC00"
                            }
                        }
                    })
                    Name (C6A1, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-fixed-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }
                    })
                    Name (C6A2, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-fixed-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x06
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUF4"
                            }
                        }
                    })
                    Name (BUF4, Buffer (0x10)
                    {
                        /* 0000 */  0x03, 0x00, 0x01, 0x00, 0xC0, 0xEE, 0x00, 0x00,  // ........
                        /* 0008 */  0x00, 0x1E, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x00   // ........
                    })
                    Name (E01A, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x23
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "SMPU 14"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00470000
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E06A"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C1A0"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C1A1"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x12-subproperties", 
                                "C1A2"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x16-subproperties", 
                                "C1A3"
                            }
                        }
                    })
                    Name (C1A0, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BMT1"
                            }
                        }
                    })
                    Name (BMT1, Buffer (0x10)
                    {
                        /* 0000 */  0x03, 0x00, 0x01, 0x00, 0x02, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (BSP1, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-behavior-set-cbn-list", 
                                Package (0x01)
                                {
                                    0x1F40
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-behavior-set-dbn-list", 
                                Package (0x01)
                                {
                                    0x46B4
                                }
                            }
                        }
                    })
                    Name (C1A1, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-interrupt-position", 
                                0x10
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x02
                            }
                        }
                    })
                    Name (C1A2, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x03
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "HBM1"
                            }
                        }
                    })
                    Name (HBM1, Buffer (0x08)
                    {
                         0x01, 0x00, 0x01, 0x00, 0x03, 0x00, 0x00, 0x00   // ........
                    })
                    Name (C1A3, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x04
                            }
                        }
                    })
                    Name (E019, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x22
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "MFPU 14"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010032
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E01A"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C191"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C192"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x5-subproperties", 
                                "C193"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C194"
                            }
                        }
                    })
                    Name (C191, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C192, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BMT2"
                            }
                        }
                    })
                    Name (C193, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BMT2"
                            }
                        }
                    })
                    Name (C194, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "CLM4"
                            }
                        }
                    })
                    Name (CLM4, Buffer (0x14)
                    {
                        /* 0000 */  0x02, 0x00, 0x02, 0x00, 0x11, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x53, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,  // S.......
                        /* 0010 */  0x51, 0x00, 0x00, 0x00                           // Q...
                    })
                    Name (E06B, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0B
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CS 14"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cs-type", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010000
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C6B1"
                            }
                        }
                    })
                    Name (C6B1, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUF5"
                            }
                        }
                    })
                    Name (BUF5, Buffer (0x14)
                    {
                        /* 0000 */  0x02, 0x00, 0x02, 0x00, 0x09, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x80, 0xBB, 0x00, 0x00, 0x0B, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0x00, 0x77, 0x01, 0x00                           // .w..
                    })
                    Name (E01B, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "OT 14"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0180
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00020110
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E019"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-clock-connection", 
                                "E06B"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C1B0"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "LC00"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C1B1"
                            }
                        }
                    })
                    Name (C1B0, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "USG3"
                            }
                        }
                    })
                    Name (USG3, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0xAE, 0x01, 0x00, 0x00, 0x80, 0xBB, 0x00, 0x00,  // ........
                        /* 0010 */  0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (C1B1, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "DPS2"
                            }
                        }
                    })
                    Name (DPS2, Buffer (0x0104)
                    {
                        /* 0000 */  0x10, 0x00, 0x04, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x04, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0020 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0028 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0030 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0038 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0040 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0048 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0050 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0058 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0060 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0068 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0070 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0078 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0080 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0088 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0090 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0098 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0100 */  0xFF, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (EXT0, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-function-expansion-subsystem-id", 
                                0x1234
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-function-expansion-subsystem-revision-id", 
                                0x1234
                            }
                        }
                    })
                    Name (CL11, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                One
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH11"
                            }
                        }
                    })
                    Name (CL12, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH11"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH12"
                            }
                        }
                    })
                    Name (CL13, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x03
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH11"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH12"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-3-subproperties", 
                                "CH13"
                            }
                        }
                    })
                    Name (CL14, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x04
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH11"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH12"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-3-subproperties", 
                                "CH13"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-4-subproperties", 
                                "CH14"
                            }
                        }
                    })
                    Name (CH11, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x04
                            }
                        }
                    })
                    Name (CH12, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x04
                            }
                        }
                    })
                    Name (CH13, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x04
                            }
                        }
                    })
                    Name (CH14, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x04
                            }
                        }
                    })
                    Name (CL21, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                One
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH21"
                            }
                        }
                    })
                    Name (CL22, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH21"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH22"
                            }
                        }
                    })
                    Name (CL23, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x03
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH21"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH22"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-3-subproperties", 
                                "CH23"
                            }
                        }
                    })
                    Name (CL24, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x04
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH21"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH22"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-3-subproperties", 
                                "CH23"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-4-subproperties", 
                                "CH24"
                            }
                        }
                    })
                    Name (CH21, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x53
                            }
                        }
                    })
                    Name (CH22, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x53
                            }
                        }
                    })
                    Name (CH23, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x53
                            }
                        }
                    })
                    Name (CH24, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x53
                            }
                        }
                    })
                    Name (CL31, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                One
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH31"
                            }
                        }
                    })
                    Name (CL32, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH31"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH32"
                            }
                        }
                    })
                    Name (CL33, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x03
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH31"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH32"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-3-subproperties", 
                                "CH33"
                            }
                        }
                    })
                    Name (CL34, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x04
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH31"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH32"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-3-subproperties", 
                                "CH33"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-4-subproperties", 
                                "CH34"
                            }
                        }
                    })
                    Name (CH31, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x51
                            }
                        }
                    })
                    Name (CH32, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x51
                            }
                        }
                    })
                    Name (CH33, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x51
                            }
                        }
                    })
                    Name (CH34, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x51
                            }
                        }
                    })
                    Name (CL41, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                One
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH41"
                            }
                        }
                    })
                    Name (CL42, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH41"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH42"
                            }
                        }
                    })
                    Name (CL43, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x03
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH41"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH42"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-3-subproperties", 
                                "CH43"
                            }
                        }
                    })
                    Name (CL44, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x04
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH41"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH42"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-3-subproperties", 
                                "CH43"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-4-subproperties", 
                                "CH44"
                            }
                        }
                    })
                    Name (CH41, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x51
                            }
                        }
                    })
                    Name (CH42, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x51
                            }
                        }
                    })
                    Name (CH43, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x51
                            }
                        }
                    })
                    Name (CH44, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x51
                            }
                        }
                    })
                    Name (CL51, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                One
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH51"
                            }
                        }
                    })
                    Name (CL52, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH51"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH51"
                            }
                        }
                    })
                    Name (CL53, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH51"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH52"
                            }
                        }
                    })
                    Name (CH51, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x51
                            }
                        }
                    })
                    Name (CH52, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x51
                            }
                        }
                    })
                }
            }

            Device (SW25)
            {
                Method (_ADR, 0, NotSerialized)  // _ADR: Address
                {
                    If ((G104 == One))
                    {
                        Return (0x0001380102000001)
                    }
                    Else
                    {
                        Return (0x0000380102000001)
                    }
                }

                Name (_DSD, Package (0x04)  // _DSD: Device-Specific Data
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x14)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-sw-interface-revision", 
                            0x00010002
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-sdca-interface-revision", 
                            0x1000
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-wake-up-unavailable", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-test-mode-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-clock-stop-mode1-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-simplified-clockstopprepare-sm-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-clockstopprepare-timeout", 
                            0x08
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-clockstopprepare-hard-reset-behavior", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-highPHY-capable", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-paging-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bank-delay-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port15-read-behavior", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-sdca-interrupt-register-list", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-commit-register-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-source-port-list", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-sink-port-list", 
                            0x02
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-dp-0-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-data-port-type", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-peripheral-channelprepare-timeout", 
                            0x19
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-channelprepare-timeout", 
                            0x19
                        }
                    }, 

                    ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                    Package (0x03)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-dp-0-subproperties", 
                            "PDP0"
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-dp-2-source-subproperties", 
                            "PDPN"
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-dp-1-sink-subproperties", 
                            "PDPN"
                        }
                    }
                })
                Name (PDP0, Package (0x04)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x0A)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-port-max-wordlength", 
                            0x40
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-min-wordlength", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-bra-mode-list", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-flow-controlled", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-imp-def-response-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-role-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-imp-def-dp0-interrupts-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-imp-def-bpt-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-peripheral-channelprepare-timeout", 
                            0x19
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-channelprepare-timeout", 
                            0x19
                        }
                    }, 

                    ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                    Package (0x01)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-port-bra-mode-0", 
                            "BRA0"
                        }
                    }
                })
                Name (BRA0, Package (0x02)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x06)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-bra-mode-max-bus-frequency", 
                            0x00BB8000
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-mode-min-bus-frequency", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-mode-max-data-per-frame", 
                            0x01D6
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-mode-min-us-between-transactions", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-mode-max-bandwidth", 
                            0x002B07A0
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-mode-block-alignment", 
                            One
                        }
                    }
                })
                Name (PDPN, Package (0x02)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x0C)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-port-max-wordlength", 
                            0x20
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-min-wordlength", 
                            0x10
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-data-port-type", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-grouping-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-imp-def-dpn-interrupts-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-min-channel-number", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-channel-number", 
                            0x02
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-channel-combination-list", 
                            Package (0x02)
                            {
                                One, 
                                0x03
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-modes-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-block-packing-mode", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-encoding-type", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-simplified-channelprepare-sm", 
                            One
                        }
                    }
                })
                Device (AF01)
                {
                    Name (_ADR, One)  // _ADR: Address
                    Name (_DSD, Package (0x06)  // _DSD: Device-Specific Data
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdw-sw-interface-revision", 
                                0x00010002
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-function-topology-features", 
                                0x34
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x0000F000000707F2
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-list", 
                                Package (0x19)
                                {
                                    One, 
                                    0x02, 
                                    0x03, 
                                    0x04, 
                                    0x06, 
                                    0x07, 
                                    0x08, 
                                    0x09, 
                                    0x0C, 
                                    0x0D, 
                                    0x0E, 
                                    0x0F, 
                                    0x10, 
                                    0x11, 
                                    0x12, 
                                    0x13, 
                                    0x14, 
                                    0x15, 
                                    0x16, 
                                    0x18, 
                                    0x1A, 
                                    0x1B, 
                                    0x1D, 
                                    0x1F, 
                                    0x37
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-list", 
                                Package (0x03)
                                {
                                    One, 
                                    0x02, 
                                    0x03
                                }
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x2E)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2F-subproperties", 
                                "C06F"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2E-subproperties", 
                                "C06E"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2D-subproperties", 
                                "C06D"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2C-subproperties", 
                                "C06C"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x12-subproperties", 
                                "C062"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C067"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C016"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0xA-subproperties", 
                                "C010"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x9-subproperties", 
                                "C009"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "C008"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x7-subproperties", 
                                "C007"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x6-subproperties", 
                                "C006"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x5-subproperties", 
                                "C005"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C004"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C001"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x1-subproperties", 
                                "E001"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x2-subproperties", 
                                "E002"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x3-subproperties", 
                                "E003"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x4-subproperties", 
                                "E004"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x6-subproperties", 
                                "E006"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x7-subproperties", 
                                "E007"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x8-subproperties", 
                                "E008"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x9-subproperties", 
                                "E009"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0xB-subproperties", 
                                "E00B"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0xC-subproperties", 
                                "E00C"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0xD-subproperties", 
                                "E00D"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0xE-subproperties", 
                                "E00E"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0xF-subproperties", 
                                "E00F"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x10-subproperties", 
                                "E010"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x11-subproperties", 
                                "E011"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x12-subproperties", 
                                "E012"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x13-subproperties", 
                                "E013"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x14-subproperties", 
                                "E014"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x15-subproperties", 
                                "E015"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x16-subproperties", 
                                "E016"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x18-subproperties", 
                                "E018"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x19-subproperties", 
                                "E019"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x1A-subproperties", 
                                "E01A"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x1B-subproperties", 
                                "E01B"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x1D-subproperties", 
                                "E01D"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x1F-subproperties", 
                                "E01F"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x37-subproperties", 
                                "E037"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x1-subproperties", 
                                "CL01"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x2-subproperties", 
                                "CL02"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x3-subproperties", 
                                "CL03"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-function-expansion-subproperties", 
                                "EXT0"
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-function-initialization-table", 
                                "BUF0"
                            }
                        }
                    })
                    Name (BUF0, Buffer (0x37)
                    {
                        /* 0000 */  0x00, 0x08, 0x48, 0x40, 0x01, 0x28, 0x04, 0x80,  // ..H@.(..
                        /* 0008 */  0x00, 0x40, 0x29, 0x04, 0x80, 0x00, 0x00, 0x2A,  // .@)....*
                        /* 0010 */  0x04, 0x80, 0x00, 0x00, 0x2B, 0x04, 0x80, 0x00,  // ....+...
                        /* 0018 */  0x00, 0x08, 0x01, 0x40, 0x40, 0x00, 0x09, 0x01,  // ...@@...
                        /* 0020 */  0x40, 0x40, 0x00, 0x5C, 0x00, 0x80, 0x00, 0x59,  // @@.\...Y
                        /* 0028 */  0x82, 0x00, 0x80, 0x00, 0x20, 0xD2, 0x00, 0x80,  // .... ...
                        /* 0030 */  0x00, 0x04, 0x23, 0x00, 0x80, 0x00, 0x20         // ..#... 
                    })
                    Name (BUF1, Buffer (Zero){})
                    Name (BUF2, Buffer (0x05)
                    {
                         0x02, 0x80, 0x00, 0x00, 0x1A                     // .....
                    })
                    Name (C06F, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C06E, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C06D, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C06C, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C067, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }
                    })
                    Name (C062, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x13)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0xFFFF
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-0-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-1-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-2-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-3-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-4-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-5-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-6-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-7-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-8-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-9-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-10-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-11-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-12-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-13-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-14-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-15-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C016, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-interrupt-position", 
                                Zero
                            }
                        }
                    })
                    Name (C010, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C009, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C008, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }
                    })
                    Name (C007, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C006, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C005, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }
                    })
                    Name (C004, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C001, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }
                    })
                    Name (E001, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x07
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "FU21"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010006
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C924"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C903"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C925"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E010"
                            }
                        }
                    })
                    Name (C924, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C903, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-default-value", 
                                0xF580
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFV"
                            }
                        }
                    })
                    Name (BUFV, Buffer (0x10)
                    {
                        /* 0000 */  0x03, 0x00, 0x01, 0x00, 0x00, 0x9C, 0x00, 0x00,  // ........
                        /* 0008 */  0x00, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00, 0x00   // ........
                    })
                    Name (C925, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x02
                            }
                        }
                    })
                    Name (E002, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x07
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "FU 23"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x0102
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E00E"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C030"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "C031"
                            }
                        }
                    })
                    Name (C030, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x08
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }
                    })
                    Name (C031, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x08
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }
                    })
                    Name (E003, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x07
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "FU 26"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x0802
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E01F"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C032"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0xB-subproperties", 
                                "C033"
                            }
                        }
                    })
                    Name (C032, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x08
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }
                    })
                    Name (C033, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x08
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }
                    })
                    Name (E004, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x06)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0A
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "XU 22"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-firmware-dl-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-RxUMP-ownership-transition-max-delay", 
                                0x05
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x0B)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-2", 
                                "E014"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E001"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C034"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x9-subproperties", 
                                "C035"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0xA-subproperties", 
                                "C036"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C037"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x12-subproperties", 
                                "C038"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x13-subproperties", 
                                "C039"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x14-subproperties", 
                                "C040"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x15-subproperties", 
                                "C041"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x16-subproperties", 
                                "C042"
                            }
                        }
                    })
                    Name (C034, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                One
                            }
                        }
                    })
                    Name (C035, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C036, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C037, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-interrupt-position", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                One
                            }
                        }
                    })
                    Name (C038, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFZ"
                            }
                        }
                    })
                    Name (BUFZ, Buffer (0x10)
                    {
                        /* 0000 */  0x03, 0x00, 0x01, 0x00, 0x80, 0x7F, 0x00, 0x44,  // .......D
                        /* 0008 */  0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (C039, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }
                    })
                    Name (C040, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }
                    })
                    Name (C041, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFQ"
                            }
                        }
                    })
                    Name (BUFQ, Buffer (0x0C)
                    {
                        /* 0000 */  0x02, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x01, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C042, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }
                    })
                    Name (E005, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0B
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CS 24"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010004
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cs-type", 
                                Zero
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C013"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C027"
                            }
                        }
                    })
                    Name (E006, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0B
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CS 21"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010004
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cs-type", 
                                Zero
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C002"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C019"
                            }
                        }
                    })
                    Name (C002, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x08
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C019, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUF4"
                            }
                        }
                    })
                    Name (BUF4, Buffer (0x14)
                    {
                        /* 0000 */  0x02, 0x00, 0x02, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x44, 0xAC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // D.......
                        /* 0010 */  0x80, 0xBB, 0x00, 0x00                           // ....
                    })
                    Name (E007, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0B
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CS 25"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010004
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cs-type", 
                                Zero
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C013"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C027"
                            }
                        }
                    })
                    Name (C013, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x28
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C027, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUF4"
                            }
                        }
                    })
                    Name (E008, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0B
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CS 26"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010004
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cs-type", 
                                Zero
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C003"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C022"
                            }
                        }
                    })
                    Name (C003, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x28
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C022, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUF4"
                            }
                        }
                    })
                    Name (E009, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0B
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CS 28"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010004
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cs-type", 
                                Zero
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C011"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C025"
                            }
                        }
                    })
                    Name (C011, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x28
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C025, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUF4"
                            }
                        }
                    })
                    Name (E00B, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x06)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x11
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "PDE 22"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010002
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-managed-list", 
                                Package (0x01)
                                {
                                    0x04
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-typical-delay", 
                                Package (0x06)
                                {
                                    0x03, 
                                    Zero, 
                                    0x0007A120, 
                                    Zero, 
                                    0x03, 
                                    0x0007A120
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-max-delay", 
                                Package (0x06)
                                {
                                    0x03, 
                                    Zero, 
                                    0x000C3500, 
                                    Zero, 
                                    0x03, 
                                    0x000C3500
                                }
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C044"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C045"
                            }
                        }
                    })
                    Name (PDER, Buffer (0x0C)
                    {
                        /* 0000 */  0x01, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x03, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C044, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                0x03
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "PDER"
                            }
                        }
                    })
                    Name (C045, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (E00C, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x06)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x11
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "PDE 23"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010002
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-typical-delay", 
                                Package (0x06)
                                {
                                    0x03, 
                                    Zero, 
                                    0x0007A120, 
                                    Zero, 
                                    0x03, 
                                    0x0007A120
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-max-delay", 
                                Package (0x06)
                                {
                                    0x03, 
                                    Zero, 
                                    0x000C3500, 
                                    Zero, 
                                    0x03, 
                                    0x000C3500
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-managed-list", 
                                Package (0x01)
                                {
                                    0x18
                                }
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C046"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C047"
                            }
                        }
                    })
                    Name (C046, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                0x03
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "PDER"
                            }
                        }
                    })
                    Name (C047, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (E00D, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x06)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x11
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "PDE 28"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010002
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-typical-delay", 
                                Package (0x06)
                                {
                                    0x03, 
                                    Zero, 
                                    0x0007A120, 
                                    Zero, 
                                    0x03, 
                                    0x0007A120
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-max-delay", 
                                Package (0x06)
                                {
                                    0x03, 
                                    Zero, 
                                    0x000C3500, 
                                    Zero, 
                                    0x03, 
                                    0x000C3500
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-managed-list", 
                                Package (0x01)
                                {
                                    0x1D
                                }
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C048"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C049"
                            }
                        }
                    })
                    Name (C048, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                0x03
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "PDER"
                            }
                        }
                    })
                    Name (C049, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (E00E, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x21
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "UDMPU 23"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x0000001F00010000
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x07)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E01B"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C050"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x20-subproperties", 
                                "C051"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x21-subproperties", 
                                "C052"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x22-subproperties", 
                                "C053"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x23-subproperties", 
                                "C054"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x24-subproperties", 
                                "C055"
                            }
                        }
                    })
                    Name (C050, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x0C
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFJ"
                            }
                        }
                    })
                    Name (BUFJ, Buffer (0x0C)
                    {
                        /* 0000 */  0x02, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x02, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C051, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }
                        }
                    })
                    Name (C052, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }
                        }
                    })
                    Name (C053, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }
                        }
                    })
                    Name (C054, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }
                        }
                    })
                    Name (C055, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }
                        }
                    })
                    Name (E00F, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x24
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "SAPU 29"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00030000
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E004"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C056"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C057"
                            }
                        }
                    })
                    Name (C056, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C057, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFT"
                            }
                        }
                    })
                    Name (BUFT, Buffer (0x10)
                    {
                        /* 0000 */  0x03, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00   // ........
                    })
                    Name (E010, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x25
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "PPU 21"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010000
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E013"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C058"
                            }
                        }
                    })
                    Name (C058, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFR"
                            }
                        }
                    })
                    Name (BUFR, Buffer (0xB4)
                    {
                        /* 0000 */  0x0B, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x67, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // g.......
                        /* 0010 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x67, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // g.......
                        /* 0020 */  0x67, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // g.......
                        /* 0028 */  0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0030 */  0x00, 0x00, 0x00, 0x00, 0x67, 0x01, 0x00, 0x00,  // ....g...
                        /* 0038 */  0x5A, 0x00, 0x00, 0x00, 0x5A, 0x00, 0x00, 0x00,  // Z...Z...
                        /* 0040 */  0x00, 0x00, 0x00, 0x00, 0x67, 0x01, 0x00, 0x00,  // ....g...
                        /* 0048 */  0x00, 0x00, 0x00, 0x00, 0x67, 0x01, 0x00, 0x00,  // ....g...
                        /* 0050 */  0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,  // ........
                        /* 0058 */  0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0060 */  0x67, 0x01, 0x00, 0x00, 0xB4, 0x00, 0x00, 0x00,  // g.......
                        /* 0068 */  0xB4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0070 */  0x67, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // g.......
                        /* 0078 */  0x67, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // g.......
                        /* 0080 */  0x04, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,  // ........
                        /* 0088 */  0x00, 0x00, 0x00, 0x00, 0x67, 0x01, 0x00, 0x00,  // ....g...
                        /* 0090 */  0x0E, 0x01, 0x00, 0x00, 0x0E, 0x01, 0x00, 0x00,  // ........
                        /* 0098 */  0x00, 0x00, 0x00, 0x00, 0x67, 0x01, 0x00, 0x00,  // ....g...
                        /* 00A0 */  0x00, 0x00, 0x00, 0x00, 0x67, 0x01, 0x00, 0x00,  // ....g...
                        /* 00A8 */  0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 00B0 */  0x01, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (E011, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x25
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "PPU 26"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010000
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E015"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C059"
                            }
                        }
                    })
                    Name (C059, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFR"
                            }
                        }
                    })
                    Name (E012, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x30
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "TG 23"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010000
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C060"
                            }
                        }
                    })
                    Name (C060, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }
                    })
                    Name (E013, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "IT 21"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00030010
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0101
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C017"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C020"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C097"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-clock-connection", 
                                "E006"
                            }
                        }
                    })
                    Name (C097, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUD0"
                            }
                        }
                    })
                    Name (BUD0, Buffer (0x0104)
                    {
                        /* 0000 */  0x10, 0x00, 0x04, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x01, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0020 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0028 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0030 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0038 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0040 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0048 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0050 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0058 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0060 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0068 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0070 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0078 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0080 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0088 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0090 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0098 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0100 */  0xFF, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C017, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFI"
                            }
                        }
                    })
                    Name (BUFI, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x9A, 0x01, 0x00, 0x00, 0x80, 0xBB, 0x00, 0x00,  // ........
                        /* 0010 */  0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (C018, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }
                    })
                    Name (E014, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "IT 29"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0280
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x10
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C024"
                            }
                        }
                    })
                    Name (C104, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x02
                            }
                        }
                    })
                    Name (E015, Package (0x06)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "IT 26"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00030010
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0180
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C020"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C021"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C099"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-clock-connection", 
                                "E008"
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-terminal-dp-numbers", 
                                "BUF7"
                            }
                        }
                    })
                    Name (BUF7, Buffer (0x02)
                    {
                         0x05, 0x05                                       // ..
                    })
                    Name (C099, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUD1"
                            }
                        }
                    })
                    Name (BUD1, Buffer (0x0104)
                    {
                        /* 0000 */  0x10, 0x00, 0x04, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x05, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0020 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0028 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0030 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0038 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0040 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0048 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0050 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0058 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0060 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0068 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0070 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0078 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0080 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0088 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0090 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0098 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0100 */  0xFF, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C020, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFK"
                            }
                        }
                    })
                    Name (BUFK, Buffer (0x0C)
                    {
                        /* 0000 */  0x02, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x02, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C021, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFG"
                            }
                        }
                    })
                    Name (BUFG, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x9A, 0x01, 0x00, 0x00, 0x80, 0xBB, 0x00, 0x00,  // ........
                        /* 0010 */  0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (E016, Package (0x06)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "IT 28"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00030010
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0187
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C023"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C024"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C09A"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-clock-connection", 
                                "E009"
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-terminal-dp-numbers", 
                                "BUF6"
                            }
                        }
                    })
                    Name (BUF6, Buffer (0x02)
                    {
                         0x04, 0x04                                       // ..
                    })
                    Name (C09A, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUD2"
                            }
                        }
                    })
                    Name (BUD2, Buffer (0x0104)
                    {
                        /* 0000 */  0x10, 0x00, 0x04, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x04, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0020 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0028 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0030 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0038 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0040 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0048 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0050 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0058 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0060 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0068 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0070 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0078 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0080 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0088 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0090 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0098 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0100 */  0xFF, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C023, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFJ"
                            }
                        }
                    })
                    Name (C024, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFO"
                            }
                        }
                    })
                    Name (BUFO, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x9A, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (E018, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x06)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "OT 23"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x10
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0380
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-transducer-count", 
                                One
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E002"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C012"
                            }
                        }
                    })
                    Name (C012, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFU"
                            }
                        }
                    })
                    Name (BUFU, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x62, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // b.......
                        /* 0010 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (E019, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "OT 25"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00020010
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0188
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E037"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C026"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C09B"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-clock-connection", 
                                "E007"
                            }
                        }
                    })
                    Name (C09B, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUD3"
                            }
                        }
                    })
                    Name (BUD3, Buffer (0x0104)
                    {
                        /* 0000 */  0x10, 0x00, 0x04, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x02, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0020 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0028 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0030 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0038 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0040 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0048 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0050 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0058 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0060 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0068 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0070 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0078 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0080 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0088 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0090 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0098 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0100 */  0xFF, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C026, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFY"
                            }
                        }
                    })
                    Name (BUFY, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x9A, 0x01, 0x00, 0x00, 0x80, 0xBB, 0x00, 0x00,  // ........
                        /* 0010 */  0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (E01A, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "OT 28"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00020010
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0187
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E01D"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C028"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C09c"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-clock-connection", 
                                "E009"
                            }
                        }
                    })
                    Name (C09C, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUD4"
                            }
                        }
                    })
                    Name (BUD4, Buffer (0x0104)
                    {
                        /* 0000 */  0x10, 0x00, 0x04, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x03, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0020 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0028 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0030 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0038 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0040 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0048 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0050 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0058 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0060 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0068 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0070 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0078 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0080 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0088 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0090 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0098 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0100 */  0xFF, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C028, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFX"
                            }
                        }
                    })
                    Name (BUFX, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x9A, 0x01, 0x00, 0x00, 0x80, 0xBB, 0x00, 0x00,  // ........
                        /* 0010 */  0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (E01B, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "MU 26"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-2", 
                                "E003"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E00F"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C014"
                            }
                        }
                    })
                    Name (C014, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x0B)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x0C
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0xFF
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-0-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-1-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-2-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-3-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-4-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-5-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-6-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-7-dc-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFZ"
                            }
                        }
                    })
                    Name (E01D, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0A
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "XU 28"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E016"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C043"
                            }
                        }
                    })
                    Name (C043, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }
                    })
                    Name (E01F, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x22
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "MFPU 26"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x32
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E011"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C101"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C901"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x5-subproperties", 
                                "C901"
                            }
                        }
                    })
                    Name (C901, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFZ"
                            }
                        }
                    })
                    Name (E022, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x22
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "MFPU 21"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00050332
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x08)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E010"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C101"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C104"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x5-subproperties", 
                                "C105"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "C108"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x9-subproperties", 
                                "C109"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C110"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x12-subproperties", 
                                "C112"
                            }
                        }
                    })
                    Name (E037, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x21
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "UDMPU 25"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010000
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E002"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C050"
                            }
                        }
                    })
                    Name (C101, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C114, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFZ"
                            }
                        }
                    })
                    Name (C105, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }
                    })
                    Name (C108, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C109, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C110, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFJ"
                            }
                        }
                    })
                    Name (C112, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (CL01, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                One
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH00"
                            }
                        }
                    })
                    Name (CH00, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x02
                            }
                        }
                    })
                    Name (CL02, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH20"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH21"
                            }
                        }
                    })
                    Name (CH20, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x02
                            }
                        }
                    })
                    Name (CH21, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x03
                            }
                        }
                    })
                    Name (CL03, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                One
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH30"
                            }
                        }
                    })
                    Name (CH30, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x03
                            }
                        }
                    })
                    Name (EXT0, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "ti-disco-table-major-version", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "ti-disco-table-minor-version", 
                                0x10
                            }
                        }
                    })
                }
            }

            Device (SW26)
            {
                Method (_ADR, 0, NotSerialized)  // _ADR: Address
                {
                    If ((G104 == One))
                    {
                        Return (0x00013B0102000001)
                    }
                    Else
                    {
                        Return (0x00003B0102000001)
                    }
                }

                Name (_DSD, Package (0x04)  // _DSD: Device-Specific Data
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x14)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-sw-interface-revision", 
                            0x00010002
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-sdca-interface-revision", 
                            0x1000
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-wake-up-unavailable", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-test-mode-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-clock-stop-mode1-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-simplified-clockstopprepare-sm-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-clockstopprepare-timeout", 
                            0x08
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-clockstopprepare-hard-reset-behavior", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-highPHY-capable", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-paging-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bank-delay-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port15-read-behavior", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-sdca-interrupt-register-list", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-commit-register-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-source-port-list", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-sink-port-list", 
                            0x02
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-dp-0-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-data-port-type", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-peripheral-channelprepare-timeout", 
                            0x19
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-channelprepare-timeout", 
                            0x19
                        }
                    }, 

                    ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                    Package (0x03)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-dp-0-subproperties", 
                            "PDP0"
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-dp-2-source-subproperties", 
                            "PDPN"
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-dp-1-sink-subproperties", 
                            "PDPN"
                        }
                    }
                })
                Name (PDP0, Package (0x04)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x0A)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-port-max-wordlength", 
                            0x40
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-min-wordlength", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-bra-mode-list", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-flow-controlled", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-imp-def-response-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-role-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-imp-def-dp0-interrupts-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-imp-def-bpt-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-peripheral-channelprepare-timeout", 
                            0x19
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-channelprepare-timeout", 
                            0x19
                        }
                    }, 

                    ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                    Package (0x01)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-port-bra-mode-0", 
                            "BRA0"
                        }
                    }
                })
                Name (BRA0, Package (0x02)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x06)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-bra-mode-max-bus-frequency", 
                            0x00BB8000
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-mode-min-bus-frequency", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-mode-max-data-per-frame", 
                            0x01D6
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-mode-min-us-between-transactions", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-mode-max-bandwidth", 
                            0x002B07A0
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-bra-mode-block-alignment", 
                            One
                        }
                    }
                })
                Name (PDPN, Package (0x02)
                {
                    ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                    Package (0x0C)
                    {
                        Package (0x02)
                        {
                            "mipi-sdw-port-max-wordlength", 
                            0x20
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-min-wordlength", 
                            0x10
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-data-port-type", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-grouping-supported", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-imp-def-dpn-interrupts-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-min-channel-number", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-max-channel-number", 
                            0x02
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-channel-combination-list", 
                            Package (0x02)
                            {
                                One, 
                                0x03
                            }
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-modes-supported", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-block-packing-mode", 
                            One
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-port-encoding-type", 
                            Zero
                        }, 

                        Package (0x02)
                        {
                            "mipi-sdw-simplified-channelprepare-sm", 
                            One
                        }
                    }
                })
                Device (AF01)
                {
                    Name (_ADR, One)  // _ADR: Address
                    Name (_DSD, Package (0x06)  // _DSD: Device-Specific Data
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdw-sw-interface-revision", 
                                0x00010002
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-function-topology-features", 
                                0x34
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x0000F000000707F2
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-list", 
                                Package (0x19)
                                {
                                    One, 
                                    0x02, 
                                    0x03, 
                                    0x04, 
                                    0x06, 
                                    0x07, 
                                    0x08, 
                                    0x09, 
                                    0x0C, 
                                    0x0D, 
                                    0x0E, 
                                    0x0F, 
                                    0x10, 
                                    0x11, 
                                    0x12, 
                                    0x13, 
                                    0x14, 
                                    0x15, 
                                    0x16, 
                                    0x18, 
                                    0x1A, 
                                    0x1B, 
                                    0x1D, 
                                    0x1F, 
                                    0x37
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-list", 
                                Package (0x03)
                                {
                                    One, 
                                    0x02, 
                                    0x03
                                }
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x2E)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2F-subproperties", 
                                "C06F"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2E-subproperties", 
                                "C06E"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2D-subproperties", 
                                "C06D"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2C-subproperties", 
                                "C06C"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x12-subproperties", 
                                "C062"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C067"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C016"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0xA-subproperties", 
                                "C010"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x9-subproperties", 
                                "C009"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "C008"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x7-subproperties", 
                                "C007"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x6-subproperties", 
                                "C006"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x5-subproperties", 
                                "C005"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C004"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C001"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x1-subproperties", 
                                "E001"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x2-subproperties", 
                                "E002"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x3-subproperties", 
                                "E003"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x4-subproperties", 
                                "E004"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x6-subproperties", 
                                "E006"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x7-subproperties", 
                                "E007"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x8-subproperties", 
                                "E008"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x9-subproperties", 
                                "E009"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0xB-subproperties", 
                                "E00B"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0xC-subproperties", 
                                "E00C"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0xD-subproperties", 
                                "E00D"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0xE-subproperties", 
                                "E00E"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0xF-subproperties", 
                                "E00F"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x10-subproperties", 
                                "E010"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x11-subproperties", 
                                "E011"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x12-subproperties", 
                                "E012"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x13-subproperties", 
                                "E013"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x14-subproperties", 
                                "E014"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x15-subproperties", 
                                "E015"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x16-subproperties", 
                                "E016"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x18-subproperties", 
                                "E018"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x19-subproperties", 
                                "E019"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x1A-subproperties", 
                                "E01A"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x1B-subproperties", 
                                "E01B"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x1D-subproperties", 
                                "E01D"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x1F-subproperties", 
                                "E01F"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-id-0x37-subproperties", 
                                "E037"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x1-subproperties", 
                                "CL01"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x2-subproperties", 
                                "CL02"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-id-0x3-subproperties", 
                                "CL03"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-function-expansion-subproperties", 
                                "EXT0"
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-function-initialization-table", 
                                "BUF0"
                            }
                        }
                    })
                    Name (BUF0, Buffer (0x37)
                    {
                        /* 0000 */  0x00, 0x08, 0x48, 0x40, 0x04, 0x28, 0x04, 0x80,  // ..H@.(..
                        /* 0008 */  0x00, 0x40, 0x29, 0x04, 0x80, 0x00, 0x00, 0x2A,  // .@)....*
                        /* 0010 */  0x04, 0x80, 0x00, 0x00, 0x2B, 0x04, 0x80, 0x00,  // ....+...
                        /* 0018 */  0x00, 0x08, 0x01, 0x40, 0x40, 0x00, 0x09, 0x01,  // ...@@...
                        /* 0020 */  0x40, 0x40, 0x00, 0x5C, 0x00, 0x80, 0x00, 0x59,  // @@.\...Y
                        /* 0028 */  0x82, 0x00, 0x80, 0x00, 0x20, 0xD2, 0x00, 0x80,  // .... ...
                        /* 0030 */  0x00, 0x04, 0x23, 0x00, 0x80, 0x00, 0x20         // ..#... 
                    })
                    Name (BUF1, Buffer (Zero){})
                    Name (BUF2, Buffer (0x05)
                    {
                         0x02, 0x80, 0x00, 0x00, 0x1A                     // .....
                    })
                    Name (C06F, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C06E, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C06D, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C06C, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C067, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }
                    })
                    Name (C062, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x13)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0xFFFF
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-0-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-1-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-2-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-3-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-4-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-5-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-6-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-7-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-8-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-9-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-10-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-11-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-12-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-13-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-14-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-15-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C016, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-interrupt-position", 
                                Zero
                            }
                        }
                    })
                    Name (C010, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C009, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C008, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }
                    })
                    Name (C007, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C006, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C005, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }
                    })
                    Name (C004, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C001, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }
                    })
                    Name (E001, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x07
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "FU21"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010006
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C924"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C903"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C925"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E010"
                            }
                        }
                    })
                    Name (C924, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C903, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-default-value", 
                                0xF580
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFV"
                            }
                        }
                    })
                    Name (BUFV, Buffer (0x10)
                    {
                        /* 0000 */  0x03, 0x00, 0x01, 0x00, 0x00, 0x9C, 0x00, 0x00,  // ........
                        /* 0008 */  0x00, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00, 0x00   // ........
                    })
                    Name (C925, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0x02
                            }
                        }
                    })
                    Name (E002, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x07
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "FU 23"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x0102
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E00E"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C030"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "C031"
                            }
                        }
                    })
                    Name (C030, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x08
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }
                    })
                    Name (C031, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x08
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }
                    })
                    Name (E003, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x07
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "FU 26"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x0802
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E01F"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C032"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0xB-subproperties", 
                                "C033"
                            }
                        }
                    })
                    Name (C032, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x08
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }
                    })
                    Name (C033, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x08
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }
                    })
                    Name (E004, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x06)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0A
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "XU 22"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-firmware-dl-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-RxUMP-ownership-transition-max-delay", 
                                0x05
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x0B)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-2", 
                                "E014"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E001"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C034"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x9-subproperties", 
                                "C035"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0xA-subproperties", 
                                "C036"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C037"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x12-subproperties", 
                                "C038"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x13-subproperties", 
                                "C039"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x14-subproperties", 
                                "C040"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x15-subproperties", 
                                "C041"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x16-subproperties", 
                                "C042"
                            }
                        }
                    })
                    Name (C034, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                One
                            }
                        }
                    })
                    Name (C035, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C036, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C037, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-interrupt-position", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                One
                            }
                        }
                    })
                    Name (C038, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFZ"
                            }
                        }
                    })
                    Name (BUFZ, Buffer (0x10)
                    {
                        /* 0000 */  0x03, 0x00, 0x01, 0x00, 0x80, 0x7F, 0x00, 0x44,  // .......D
                        /* 0008 */  0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (C039, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }
                    })
                    Name (C040, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }
                    })
                    Name (C041, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFQ"
                            }
                        }
                    })
                    Name (BUFQ, Buffer (0x0C)
                    {
                        /* 0000 */  0x02, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x01, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C042, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }
                    })
                    Name (E005, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0B
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CS 24"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010004
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cs-type", 
                                Zero
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C013"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C027"
                            }
                        }
                    })
                    Name (E006, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0B
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CS 21"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010004
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cs-type", 
                                Zero
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C002"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C019"
                            }
                        }
                    })
                    Name (C002, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x08
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C019, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUF4"
                            }
                        }
                    })
                    Name (BUF4, Buffer (0x14)
                    {
                        /* 0000 */  0x02, 0x00, 0x02, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x44, 0xAC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // D.......
                        /* 0010 */  0x80, 0xBB, 0x00, 0x00                           // ....
                    })
                    Name (E007, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0B
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CS 25"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010004
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cs-type", 
                                Zero
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C013"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C027"
                            }
                        }
                    })
                    Name (C013, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x28
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C027, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUF4"
                            }
                        }
                    })
                    Name (E008, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0B
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CS 26"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010004
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cs-type", 
                                Zero
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C003"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C022"
                            }
                        }
                    })
                    Name (C003, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x28
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C022, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUF4"
                            }
                        }
                    })
                    Name (E009, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0B
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "CS 28"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010004
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cs-type", 
                                Zero
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x2-subproperties", 
                                "C011"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C025"
                            }
                        }
                    })
                    Name (C011, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x28
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C025, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUF4"
                            }
                        }
                    })
                    Name (E00B, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x06)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x11
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "PDE 22"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010002
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-managed-list", 
                                Package (0x01)
                                {
                                    0x04
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-typical-delay", 
                                Package (0x06)
                                {
                                    0x03, 
                                    Zero, 
                                    0x0007A120, 
                                    Zero, 
                                    0x03, 
                                    0x0007A120
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-max-delay", 
                                Package (0x06)
                                {
                                    0x03, 
                                    Zero, 
                                    0x000C3500, 
                                    Zero, 
                                    0x03, 
                                    0x000C3500
                                }
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C044"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C045"
                            }
                        }
                    })
                    Name (PDER, Buffer (0x0C)
                    {
                        /* 0000 */  0x01, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x03, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C044, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                0x03
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "PDER"
                            }
                        }
                    })
                    Name (C045, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (E00C, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x06)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x11
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "PDE 23"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010002
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-typical-delay", 
                                Package (0x06)
                                {
                                    0x03, 
                                    Zero, 
                                    0x0007A120, 
                                    Zero, 
                                    0x03, 
                                    0x0007A120
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-max-delay", 
                                Package (0x06)
                                {
                                    0x03, 
                                    Zero, 
                                    0x000C3500, 
                                    Zero, 
                                    0x03, 
                                    0x000C3500
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-managed-list", 
                                Package (0x01)
                                {
                                    0x18
                                }
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C046"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C047"
                            }
                        }
                    })
                    Name (C046, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                0x03
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "PDER"
                            }
                        }
                    })
                    Name (C047, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (E00D, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x06)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x11
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "PDE 28"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010002
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-typical-delay", 
                                Package (0x06)
                                {
                                    0x03, 
                                    Zero, 
                                    0x0007A120, 
                                    Zero, 
                                    0x03, 
                                    0x0007A120
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-transition-max-delay", 
                                Package (0x06)
                                {
                                    0x03, 
                                    Zero, 
                                    0x000C3500, 
                                    Zero, 
                                    0x03, 
                                    0x000C3500
                                }
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-powerdomain-managed-list", 
                                Package (0x01)
                                {
                                    0x1D
                                }
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C048"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C049"
                            }
                        }
                    })
                    Name (C048, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                0x03
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "PDER"
                            }
                        }
                    })
                    Name (C049, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (E00E, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x21
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "UDMPU 23"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x0000001F00010000
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x07)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E01B"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C050"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x20-subproperties", 
                                "C051"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x21-subproperties", 
                                "C052"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x22-subproperties", 
                                "C053"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x23-subproperties", 
                                "C054"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x24-subproperties", 
                                "C055"
                            }
                        }
                    })
                    Name (C050, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x0C
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFJ"
                            }
                        }
                    })
                    Name (BUFJ, Buffer (0x0C)
                    {
                        /* 0000 */  0x02, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x02, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C051, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }
                        }
                    })
                    Name (C052, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }
                        }
                    })
                    Name (C053, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }
                        }
                    })
                    Name (C054, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }
                        }
                    })
                    Name (C055, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }
                        }
                    })
                    Name (E00F, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x24
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "SAPU 29"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00030000
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E004"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C056"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C057"
                            }
                        }
                    })
                    Name (C056, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }
                    })
                    Name (C057, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x03
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFT"
                            }
                        }
                    })
                    Name (BUFT, Buffer (0x10)
                    {
                        /* 0000 */  0x03, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00   // ........
                    })
                    Name (E010, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x25
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "PPU 21"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010000
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E013"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C058"
                            }
                        }
                    })
                    Name (C058, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFR"
                            }
                        }
                    })
                    Name (BUFR, Buffer (0xB4)
                    {
                        /* 0000 */  0x0B, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x67, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // g.......
                        /* 0010 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x67, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // g.......
                        /* 0020 */  0x67, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // g.......
                        /* 0028 */  0x04, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0030 */  0x00, 0x00, 0x00, 0x00, 0x67, 0x01, 0x00, 0x00,  // ....g...
                        /* 0038 */  0x5A, 0x00, 0x00, 0x00, 0x5A, 0x00, 0x00, 0x00,  // Z...Z...
                        /* 0040 */  0x00, 0x00, 0x00, 0x00, 0x67, 0x01, 0x00, 0x00,  // ....g...
                        /* 0048 */  0x00, 0x00, 0x00, 0x00, 0x67, 0x01, 0x00, 0x00,  // ....g...
                        /* 0050 */  0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0058 */  0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0060 */  0x67, 0x01, 0x00, 0x00, 0xB4, 0x00, 0x00, 0x00,  // g.......
                        /* 0068 */  0xB4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0070 */  0x67, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // g.......
                        /* 0078 */  0x67, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // g.......
                        /* 0080 */  0x01, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,  // ........
                        /* 0088 */  0x00, 0x00, 0x00, 0x00, 0x67, 0x01, 0x00, 0x00,  // ....g...
                        /* 0090 */  0x0E, 0x01, 0x00, 0x00, 0x0E, 0x01, 0x00, 0x00,  // ........
                        /* 0098 */  0x00, 0x00, 0x00, 0x00, 0x67, 0x01, 0x00, 0x00,  // ....g...
                        /* 00A0 */  0x00, 0x00, 0x00, 0x00, 0x67, 0x01, 0x00, 0x00,  // ....g...
                        /* 00A8 */  0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,  // ........
                        /* 00B0 */  0x01, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (E011, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x25
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "PPU 26"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010000
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E015"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C059"
                            }
                        }
                    })
                    Name (C059, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFR"
                            }
                        }
                    })
                    Name (E012, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x30
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "TG 23"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010000
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C060"
                            }
                        }
                    })
                    Name (C060, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-number-default-value", 
                                Zero
                            }
                        }
                    })
                    Name (E013, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "IT 21"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00030010
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0101
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C017"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C020"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C097"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-clock-connection", 
                                "E006"
                            }
                        }
                    })
                    Name (C097, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUD0"
                            }
                        }
                    })
                    Name (BUD0, Buffer (0x0104)
                    {
                        /* 0000 */  0x10, 0x00, 0x04, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x01, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0020 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0028 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0030 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0038 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0040 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0048 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0050 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0058 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0060 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0068 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0070 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0078 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0080 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0088 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0090 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0098 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0100 */  0xFF, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C017, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFI"
                            }
                        }
                    })
                    Name (BUFI, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x9A, 0x01, 0x00, 0x00, 0x80, 0xBB, 0x00, 0x00,  // ........
                        /* 0010 */  0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (C018, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }
                    })
                    Name (E014, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "IT 29"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0280
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x10
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C024"
                            }
                        }
                    })
                    Name (C104, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                0x02
                            }
                        }
                    })
                    Name (E015, Package (0x06)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "IT 26"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00030010
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0180
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C020"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C021"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C099"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-clock-connection", 
                                "E008"
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-terminal-dp-numbers", 
                                "BUF7"
                            }
                        }
                    })
                    Name (BUF7, Buffer (0x02)
                    {
                         0x05, 0x05                                       // ..
                    })
                    Name (C099, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUD1"
                            }
                        }
                    })
                    Name (BUD1, Buffer (0x0104)
                    {
                        /* 0000 */  0x10, 0x00, 0x04, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x05, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0020 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0028 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0030 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0038 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0040 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0048 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0050 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0058 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0060 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0068 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0070 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0078 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0080 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0088 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0090 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0098 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0100 */  0xFF, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C020, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFK"
                            }
                        }
                    })
                    Name (BUFK, Buffer (0x0C)
                    {
                        /* 0000 */  0x02, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x02, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C021, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFG"
                            }
                        }
                    })
                    Name (BUFG, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x9A, 0x01, 0x00, 0x00, 0x80, 0xBB, 0x00, 0x00,  // ........
                        /* 0010 */  0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (E016, Package (0x06)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "IT 28"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00030010
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0187
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C023"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C024"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C09A"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-clock-connection", 
                                "E009"
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-terminal-dp-numbers", 
                                "BUF6"
                            }
                        }
                    })
                    Name (BUF6, Buffer (0x02)
                    {
                         0x04, 0x04                                       // ..
                    })
                    Name (C09A, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUD2"
                            }
                        }
                    })
                    Name (BUD2, Buffer (0x0104)
                    {
                        /* 0000 */  0x10, 0x00, 0x04, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x04, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0020 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0028 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0030 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0038 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0040 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0048 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0050 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0058 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0060 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0068 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0070 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0078 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0080 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0088 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0090 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0098 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0100 */  0xFF, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C023, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFJ"
                            }
                        }
                    })
                    Name (C024, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFO"
                            }
                        }
                    })
                    Name (BUFO, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x9A, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (E018, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x06)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "OT 23"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x10
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0380
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-transducer-count", 
                                One
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E002"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C012"
                            }
                        }
                    })
                    Name (C012, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFU"
                            }
                        }
                    })
                    Name (BUFU, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x62, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // b.......
                        /* 0010 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (E019, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "OT 25"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00020010
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0188
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E037"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C026"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C09B"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-clock-connection", 
                                "E007"
                            }
                        }
                    })
                    Name (C09B, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUD3"
                            }
                        }
                    })
                    Name (BUD3, Buffer (0x0104)
                    {
                        /* 0000 */  0x10, 0x00, 0x04, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x02, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0020 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0028 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0030 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0038 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0040 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0048 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0050 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0058 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0060 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0068 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0070 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0078 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0080 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0088 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0090 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0098 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0100 */  0xFF, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C026, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFY"
                            }
                        }
                    })
                    Name (BUFY, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x9A, 0x01, 0x00, 0x00, 0x80, 0xBB, 0x00, 0x00,  // ........
                        /* 0010 */  0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (E01A, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x05)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x03
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "OT 28"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00020010
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-type", 
                                0x0187
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E01D"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C028"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x11-subproperties", 
                                "C09c"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-terminal-clock-connection", 
                                "E009"
                            }
                        }
                    })
                    Name (C09C, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUD4"
                            }
                        }
                    })
                    Name (BUD4, Buffer (0x0104)
                    {
                        /* 0000 */  0x10, 0x00, 0x04, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x03, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0010 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0020 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0028 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0030 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0038 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0040 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0048 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0050 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0058 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0060 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0068 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0070 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0078 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0080 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0088 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0090 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0098 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00A8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00B8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00C8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00D8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00E8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F0 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 00F8 */  0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,  // ........
                        /* 0100 */  0xFF, 0x00, 0x00, 0x00                           // ....
                    })
                    Name (C028, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFX"
                            }
                        }
                    })
                    Name (BUFX, Buffer (0x20)
                    {
                        /* 0000 */  0x07, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,  // ........
                        /* 0008 */  0x9A, 0x01, 0x00, 0x00, 0x80, 0xBB, 0x00, 0x00,  // ........
                        /* 0010 */  0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // ........
                        /* 0018 */  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // ........
                    })
                    Name (E01B, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "MU 26"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x06
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-2", 
                                "E003"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E00F"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C014"
                            }
                        }
                    })
                    Name (C014, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x0B)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x0C
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-list", 
                                0xFF
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-0-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-1-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-2-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-3-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-4-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-5-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-6-dc-value", 
                                Zero
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-cn-7-dc-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFZ"
                            }
                        }
                    })
                    Name (E01D, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x0A
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "XU 28"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E016"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C043"
                            }
                        }
                    })
                    Name (C043, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }
                    })
                    Name (E01F, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x22
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "MFPU 26"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x32
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E011"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C101"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C901"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x5-subproperties", 
                                "C901"
                            }
                        }
                    })
                    Name (C901, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFZ"
                            }
                        }
                    })
                    Name (E022, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x22
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "MFPU 21"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00050332
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x08)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E010"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x1-subproperties", 
                                "C101"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x4-subproperties", 
                                "C104"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x5-subproperties", 
                                "C105"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x8-subproperties", 
                                "C108"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x9-subproperties", 
                                "C109"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C110"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x12-subproperties", 
                                "C112"
                            }
                        }
                    })
                    Name (E037, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x04)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-entity-type", 
                                0x21
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-entity-label", 
                                "UDMPU 25"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-list", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-list", 
                                0x00010000
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-input-pin-1", 
                                "E002"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-0x10-subproperties", 
                                "C050"
                            }
                        }
                    })
                    Name (C101, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C114, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFZ"
                            }
                        }
                    })
                    Name (C105, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }
                    })
                    Name (C108, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C109, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (C110, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                One
                            }
                        }, 

                        ToUUID ("edb12dd0-363d-4085-a3d2-49522ca160c4") /* Unknown UUID */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-range", 
                                "BUFJ"
                            }
                        }
                    })
                    Name (C112, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-control-access-layer", 
                                0x04
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-access-mode", 
                                0x05
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-control-dc-value", 
                                Zero
                            }
                        }
                    })
                    Name (CL01, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                One
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH00"
                            }
                        }
                    })
                    Name (CH00, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x03
                            }
                        }
                    })
                    Name (CL02, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                0x02
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH20"
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-channel-2-subproperties", 
                                "CH21"
                            }
                        }
                    })
                    Name (CH20, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x02
                            }
                        }
                    })
                    Name (CH21, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x03
                            }
                        }
                    })
                    Name (CL03, Package (0x04)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-count", 
                                One
                            }
                        }, 

                        ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                        Package (0x01)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-channel-1-subproperties", 
                                "CH30"
                            }
                        }
                    })
                    Name (CH30, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x03)
                        {
                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-id", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-purpose", 
                                One
                            }, 

                            Package (0x02)
                            {
                                "mipi-sdca-cluster-channel-relationship", 
                                0x02
                            }
                        }
                    })
                    Name (EXT0, Package (0x02)
                    {
                        ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                        Package (0x02)
                        {
                            Package (0x02)
                            {
                                "ti-disco-table-major-version", 
                                0x02
                            }, 

                            Package (0x02)
                            {
                                "ti-disco-table-minor-version", 
                                0x10
                            }
                        }
                    })
                }
            }
        }

        Device (SDWS)
        {
            Name (_ADR, 0x06)  // _ADR: Address
            Name (_DSD, Package (0x04)  // _DSD: Device-Specific Data
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acp-audio-device-interface-version", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-device-type", 
                        0x06
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "acp-audio-device-eps", 
                        Package (0x04)
                        {
                            "EP00", 
                            "EP01", 
                            "EP02", 
                            "EP03"
                        }
                    }
                }
            })
            Name (EP00, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x04)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-dsp-offload-supported", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-category", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-ultrasound-supported", 
                        Zero
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-format", 
                        "FT00"
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-apo-fx-type-ex", 
                        "EFX0"
                    }
                }
            })
            Name (FT00, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-format-max-channels", 
                        0x02
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-format-sampling-frequency", 
                        Package (0x01)
                        {
                            0xBB80
                        }
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-format-bits-per-sample", 
                        Package (0x02)
                        {
                            0x20, 
                            0x10
                        }
                    }
                }
            })
            Name (EFX0, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "{E5E0FB95-F997-4EB4-9580-35A81438FE5B}", 
                        "{E04EF10E-DA36-4692-A71E-0077161AED54}"
                    }
                }
            })
            Name (EP01, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x0D)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-category", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-voice-activation-supported", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-voice-activation-ddi-version", 
                        0x02
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-voice-activation-agents", 
                        Package (0x02)
                        {
                            0x04, 
                            0x40
                        }
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-mic-startup-silence-supported", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-dsp-offload-supported", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-ultrasound-supported", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-software-loopback-supported", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-ai-noise-reduction-supported", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-default-gain", 
                        Package (0x02)
                        {
                            0x19, 
                            0x08
                        }
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-channel-order", 
                        Package (0x08)
                        {
                            One, 
                            Zero, 
                            Zero, 
                            Zero, 
                            Zero, 
                            Zero, 
                            Zero, 
                            Zero
                        }
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-kws-presets", 
                        Package (0x09)
                        {
                            0x02, 
                            0x50, 
                            Zero, 
                            One, 
                            0x02, 
                            0x0B01, 
                            One, 
                            Zero, 
                            One
                        }
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-format", 
                        "FT01"
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-mic-array-geometry", 
                        "EMAG"
                    }
                }
            })
            Name (FT01, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-format-max-channels", 
                        0x02
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-format-sampling-frequency", 
                        Package (0x01)
                        {
                            0xBB80
                        }
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-format-bits-per-sample", 
                        Package (0x02)
                        {
                            0x20, 
                            0x10
                        }
                    }
                }
            })
            Name (EFX1, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x00){}
            })
            Name (EP02, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-dsp-offload-supported", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-category", 
                        0x02
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-format", 
                        "FT02"
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-apo-fx-type-ex", 
                        "EFX2"
                    }
                }
            })
            Name (FT02, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-format-max-channels", 
                        0x02
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-format-sampling-frequency", 
                        Package (0x01)
                        {
                            0x00017700
                        }
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-format-bits-per-sample", 
                        Package (0x02)
                        {
                            0x20, 
                            0x10
                        }
                    }
                }
            })
            Name (EFX2, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x01)
                {
                    Package (0x02)
                    {
                        "{E5E0FB95-F997-4EB4-9580-35A81438FE5B}", 
                        "{E04EF10E-DA36-4692-A71E-0077161AED54}"
                    }
                }
            })
            Name (EP03, Package (0x04)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x0D)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-type", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-category", 
                        0x02
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-voice-activation-supported", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-voice-activation-ddi-version", 
                        0x02
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-voice-activation-agents", 
                        Package (0x02)
                        {
                            0x04, 
                            0x40
                        }
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-mic-startup-silence-supported", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-dsp-offload-supported", 
                        One
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-ultrasound-supported", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-software-loopback-supported", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-ai-noise-reduction-supported", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-default-gain", 
                        Package (0x02)
                        {
                            0x19, 
                            0x08
                        }
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-channel-order", 
                        Package (0x08)
                        {
                            One, 
                            Zero, 
                            Zero, 
                            Zero, 
                            Zero, 
                            Zero, 
                            Zero, 
                            Zero
                        }
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-kws-presets", 
                        Package (0x09)
                        {
                            0x02, 
                            0x50, 
                            Zero, 
                            One, 
                            0x02, 
                            0x0B01, 
                            One, 
                            Zero, 
                            One
                        }
                    }
                }, 

                ToUUID ("dbb8e3e6-5886-4ba6-8795-1319f52a966b") /* Hierarchical Data Extension */, 
                Package (0x02)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-format", 
                        "FT03"
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-mic-array-geometry", 
                        "EMAG"
                    }
                }
            })
            Name (FT03, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-format-max-channels", 
                        0x02
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-format-sampling-frequency", 
                        Package (0x01)
                        {
                            0xBB80
                        }
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-format-bits-per-sample", 
                        Package (0x02)
                        {
                            0x20, 
                            0x10
                        }
                    }
                }
            })
            Name (EMAG, Package (0x02)
            {
                ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301") /* Device Properties for _DSD */, 
                Package (0x03)
                {
                    Package (0x02)
                    {
                        "acp-audio-ep-mic-array-version", 
                        0x0100
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-mic-array-type", 
                        Zero
                    }, 

                    Package (0x02)
                    {
                        "acp-audio-ep-mic-array-number-of-microphones", 
                        0x02
                    }
                }
            })
        }

        Device (USBS)
        {
            Name (_ADR, 0x07)  // _ADR: Address
        }
    }
}

