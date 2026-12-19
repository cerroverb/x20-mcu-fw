	IL_00d2:  br IL_0290

	IL_00d7:  ldarg.1 
	IL_00d8:  ldstr "SKU name"
	IL_00dd:  call bool string::op_Equality(string, string)
	IL_00e2:  brtrue IL_01be

	IL_00e7:  br IL_0290

	IL_00ec:  ldarg.1 
	IL_00ed:  ldstr "Gamepad device"
	IL_00f2:  call bool string::op_Equality(string, string)
	IL_00f7:  brtrue IL_01e1

	IL_00fc:  br IL_0290

	IL_0101:  ldarg.1 
	IL_0102:  ldstr "Debug"
	IL_0107:  call bool string::op_Equality(string, string)
	IL_010c:  brtrue IL_0204

	IL_0111:  br IL_0290

	IL_0116:  ldarg.1 
	IL_0117:  ldstr "Main bin name"
	IL_011c:  call bool string::op_Equality(string, string)
	IL_0121:  brtrue IL_0227

	IL_0126:  br IL_0290

	IL_012b:  ldarg.1 
	IL_012c:  ldstr "Force update"
	IL_0131:  call bool string::op_Equality(string, string)
	IL_0136:  brtrue IL_024a

	IL_013b:  br IL_0290

	IL_0140:  ldarg.1 
	IL_0141:  ldstr "Aging mode"
	IL_0146:  call bool string::op_Equality(string, string)
	IL_014b:  brtrue IL_026d

	IL_0150:  br IL_0290

	IL_0155:  ldarg.0 
	IL_0156:  ldstr "ROGKBFWUpdate"
	IL_015b:  ldstr "Version"
	IL_0160:  ldstr "0"
	IL_0165:  ldloc.0 
	IL_0166:  ldc.i4 255
	IL_016b:  ldarg.2 
	IL_016c:  call instance void class ROGNEWUI.CommonFunctions::GetProfile(string, string, string, class [mscorlib]System.Text.StringBuilder, int32, string)
	IL_0171:  ldloc.0 
	IL_0172:  callvirt instance string object::ToString()
	IL_0177:  ret 
	IL_0178:  ldarg.0 
	IL_0179:  ldstr "DEVICE"
	IL_017e:  ldstr "PID"
	IL_0183:  ldstr "0"
	IL_0188:  ldloc.0 
	IL_0189:  ldc.i4 255
	IL_018e:  ldarg.2 
	IL_018f:  call instance void class ROGNEWUI.CommonFunctions::GetProfile(string, string, string, class [mscorlib]System.Text.StringBuilder, int32, string)
	IL_0194:  ldloc.0 
	IL_0195:  callvirt instance string object::ToString()
	IL_019a:  ret 
	IL_019b:  ldarg.0 
	IL_019c:  ldstr "VENDOR"
	IL_01a1:  ldstr "From"
	IL_01a6:  ldstr "0"
	IL_01ab:  ldloc.0 
	IL_01ac:  ldc.i4 255
	IL_01b1:  ldarg.2 
	IL_01b2:  call instance void class ROGNEWUI.CommonFunctions::GetProfile(string, string, string, class [mscorlib]System.Text.StringBuilder, int32, string)
	IL_01b7:  ldloc.0 
	IL_01b8:  callvirt instance string object::ToString()
	IL_01bd:  ret 
	IL_01be:  ldarg.0 
	IL_01bf:  ldstr "SKU_NAME_COMPARE"
	IL_01c4:  ldstr "NUM"
	IL_01c9:  ldstr "0"
	IL_01ce:  ldloc.0 
	IL_01cf:  ldc.i4 255
	IL_01d4:  ldarg.2 
	IL_01d5:  call instance void class ROGNEWUI.CommonFunctions::GetProfile(string, string, string, class [mscorlib]System.Text.StringBuilder, int32, string)
	IL_01da:  ldloc.0 
	IL_01db:  callvirt instance string object::ToString()
	IL_01e0:  ret 
	IL_01e1:  ldarg.0 
	IL_01e2:  ldstr "SPECIAL_DEVICE"
	IL_01e7:  ldstr "GAMEPAD"
	IL_01ec:  ldstr "0"
	IL_01f1:  ldloc.0 
	IL_01f2:  ldc.i4 255
	IL_01f7:  ldarg.2 
	IL_01f8:  call instance void class ROGNEWUI.CommonFunctions::GetProfile(string, string, string, class [mscorlib]System.Text.StringBuilder, int32, string)
	IL_01fd:  ldloc.0 
	IL_01fe:  callvirt instance string object::ToString()
	IL_0203:  ret 
	IL_0204:  ldarg.0 
	IL_0205:  ldstr "DEBUG"
	IL_020a:  ldstr "NUMBER"
	IL_020f:  ldstr "0"
	IL_0214:  ldloc.0 
	IL_0215:  ldc.i4 255
	IL_021a:  ldarg.2 
	IL_021b:  call instance void class ROGNEWUI.CommonFunctions::GetProfile(string, string, string, class [mscorlib]System.Text.StringBuilder, int32, string)
	IL_0220:  ldloc.0 
	IL_0221:  callvirt instance string object::ToString()
	IL_0226:  ret 
	IL_0227:  ldarg.0 
	IL_0228:  ldstr "MAINBIN"
	IL_022d:  ldstr "NAME"
	IL_0232:  ldstr "0"
	IL_0237:  ldloc.0 
	IL_0238:  ldc.i4 255
	IL_023d:  ldarg.2 
	IL_023e:  call instance void class ROGNEWUI.CommonFunctions::GetProfile(string, string, string, class [mscorlib]System.Text.StringBuilder, int32, string)
	IL_0243:  ldloc.0 
	IL_0244:  callvirt instance string object::ToString()
	IL_0249:  ret 
	IL_024a:  ldarg.0 
	IL_024b:  ldstr "FORCE"
	IL_0250:  ldstr "ForceUpdate"
	IL_0255:  ldstr "0"
	IL_025a:  ldloc.0 
	IL_025b:  ldc.i4 255
	IL_0260:  ldarg.2 
	IL_0261:  call instance void class ROGNEWUI.CommonFunctions::GetProfile(string, string, string, class [mscorlib]System.Text.StringBuilder, int32, string)
	IL_0266:  ldloc.0 
	IL_0267:  callvirt instance string object::ToString()
	IL_026c:  ret 
	IL_026d:  ldarg.0 
	IL_026e:  ldstr "AGING"
	IL_0273:  ldstr "Aging mode"
	IL_0278:  ldstr "0"
	IL_027d:  ldloc.0 
	IL_027e:  ldc.i4 255
	IL_0283:  ldarg.2 
	IL_0284:  call instance void class ROGNEWUI.CommonFunctions::GetProfile(string, string, string, class [mscorlib]System.Text.StringBuilder, int32, string)
	IL_0289:  ldloc.0 
	IL_028a:  callvirt instance string object::ToString()
	IL_028f:  ret 
	IL_0290:  ldstr "NULL"
	IL_0295:  ret 
    } // end of method CommonFunctions::readversionini

    // method line 23
    .method public hidebysig specialname rtspecialname 
           instance default void '.ctor' ()  cil managed 
    {
        // Method begins at RVA 0x311e
	// Code size 7 (0x7)
	.maxstack 8
	IL_0000:  ldarg.0 
	IL_0001:  call instance void object::'.ctor'()
	IL_0006:  ret 
    } // end of method CommonFunctions::.ctor

  } // end of class ROGNEWUI.CommonFunctions
}
