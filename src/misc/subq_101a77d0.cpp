// Opcode predicates in misc.obj.

// Opcodes of instructions that fault when the memory operand is not 16-byte aligned.
// @ 0x101a77d0 forced 0,1,2,3,22,41,42,43,44,28,14,19,20,21,54,8,9,45,46,47,27~,4,5,6,7~,10,15,16,17,18,35,36,37,38,39,40,51,23,24,25,26,29,30,31,32,11,12,13/52,53~,33,34,48,49,50; speed off; counts entry=1000 fill v@1=40:10,41:10,42:10,44:10,45:10,46:10,48:10,49:10,50:10,52:10,54:10,56:10,58:10,59:10,60:10,62:10,64:10,65:10,66:10,68:10,70:10,72:10,82:10,84:10,88:10,89:10,90:10,92:10,98:1000,99:10,109:10,110:10,112:10,113:10,114:10,116:10,120:10,121:10,122:10,124:10,126:10,128:10,130:10,132:10,134:10,136:10,138:10,140:10,142:10,144:10,146:10,147:10,173:10,174:10,176:10,178:10,180:10,182:10,183:10,184:10,185:10,186:10,188:10,190:10,192:10,194:10,196:10,197:10,198:10,200:10,202:10,204:10,206:10,207:10,208:10,210:10,212:10,214:10,216:10,218:10,220:10,222:10,224:10,226:10,227:10,228:10,230:10,232:10,234:10,236:10,238:10,240:10,242:10,243:10,244:10,245:10,246:10,247:10,248:10,249:10,250:10,252:10,254:10,256:10,258:10,260:10,262:10,264:10,266:10,268:10,270:10,272:10,274:10,276:10,278:10,280:10,282:10,284:10,286:10,288:10,290:10,292:10,293:10,294:10,296:10,298:10,300:10,302:10,304:10,306:10,307:10,308:10,309:10,310:10,312:10,314:10,316:10,318:10,320:10,322:10,324:10,325:10,326:10,328:10,330:10,332:10,334:10,335:10,336:10,338:10,340:10,342:10,343:10,344:10,346:10,347:10,348:10,350:10,351:10,352:10,354:10,355:10,356:10,358:10,360:10,362:10,363:10,364:10,366:10,368:10,370:10,371:10,372:10,374:10,376:10,378:10,380:10,382:10,384:10,385:10,386:10,388:10,389:10,390:10,391:10,392:10,394:10,396:10
int __fastcall MscOpcodeFaultsIfNot16ByteAligned(unsigned long op)
{
    switch (op) {
    case 0x4: case 0x5: case 0x8: case 0x9: case 0xb: case 0xc: case 0xd: case 0xe:
    case 0x33: case 0x34: case 0x37: case 0x38: case 0x3b: case 0x3c:
    case 0x3f: case 0x40: case 0x43: case 0x44: case 0x47: case 0x48:
    case 0x4b: case 0x4c: case 0x50: case 0x51:
    case 0x5a: case 0x5b: case 0x5c: case 0x5d: case 0x5e:
    case 0x61: case 0x62: case 0x63:
    case 0x6a: case 0x6b: case 0x6c: case 0x6d:
    case 0x77: case 0x78:
    case 0xee: case 0xef: case 0xf0: case 0xf1:
    case 0x131: case 0x132: case 0x136: case 0x137: case 0x13c: case 0x13d:
    case 0x142: case 0x14c: case 0x14e: case 0x14f: case 0x156: case 0x157:
    case 0x164: case 0x165: case 0x16e: case 0x16f: case 0x176: case 0x177:
    case 0x19b: case 0x19c: case 0x19d: case 0x19e: case 0x19f: case 0x1a0:
    case 0x1a1: case 0x1a2: case 0x1a3: case 0x1a4: case 0x1a5: case 0x1a6: case 0x1a7:
    case 0x1a9:
    case 0x1ab: case 0x1ac: case 0x1ad: case 0x1ae: case 0x1af: case 0x1b0: case 0x1b1:
    case 0x1c9: case 0x1ca: case 0x1cb: case 0x1cc: case 0x1cd:
    case 0x1cf: case 0x1d0: case 0x1d1: case 0x1d2: case 0x1d3:
    case 0x1d6:
    case 0x1dd: case 0x1de: case 0x1df: case 0x1e0: case 0x1e1: case 0x1e2:
    case 0x1e4: case 0x1e5: case 0x1e6: case 0x1e7: case 0x1e8:
    case 0x1ea: case 0x1eb: case 0x1ec: case 0x1ed: case 0x1ee: case 0x1ef:
    case 0x1f0: case 0x1f1: case 0x1f2: case 0x1f3:
    case 0x1f5: case 0x1f6: case 0x1f7: case 0x1f8: case 0x1f9: case 0x1fa:
    case 0x1fb: case 0x1fc:
    case 0x1ff: case 0x201: case 0x218:
    case 0x231: case 0x232: case 0x233: case 0x234: case 0x235: case 0x236:
    case 0x237: case 0x238: case 0x239: case 0x23a: case 0x23b: case 0x23c:
    case 0x23d: case 0x23e: case 0x23f: case 0x240: case 0x241: case 0x242:
    case 0x243: case 0x244: case 0x245: case 0x246:
    case 0x249: case 0x24a: case 0x24b: case 0x24c: case 0x24d: case 0x24e: case 0x24f:
    case 0x253:
    case 0x257: case 0x258: case 0x259: case 0x25a: case 0x25b: case 0x25c: case 0x25d: case 0x25e:
    case 0x26b: case 0x26c: case 0x26d: case 0x26e: case 0x26f:
    case 0x272: case 0x273: case 0x274: case 0x275:
    case 0x28c: case 0x28d: case 0x294: case 0x295: case 0x29f: case 0x2a0:
    case 0x2a8: case 0x2a9: case 0x2aa: case 0x2ab:
    case 0x2b6: case 0x2b7: case 0x2b8: case 0x2b9:
    case 0x2cf: case 0x2d0: case 0x2d1: case 0x2d2: case 0x2d3: case 0x2d4: case 0x2d5:
    case 0x326: case 0x327: case 0x32a:
    case 0x338: case 0x339: case 0x33a: case 0x33b:
        return 1;
    default:
        return 0;
    }
}
