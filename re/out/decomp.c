/* ==== _init @ 080487d4 ==== */

int _init(EVP_PKEY_CTX *ctx)

{
  int iVar1;
  
  FUN_080489b4();
  FUN_08048a50();
  iVar1 = FUN_0805e0b0();
  return iVar1;
}


/* ==== FUN_080487ec @ 080487ec ==== */

void FUN_080487ec(void)

{
  (*(code *)PTR_0805f9c8)();
  return;
}


/* ==== entry @ 08048990 ==== */

void processEntry entry(undefined4 param_1,undefined4 param_2,undefined1 param_3)

{
  undefined1 auStack_4 [4];
  
  __libc_start_main(FUN_080492a4,param_2,&param_3,_init,_fini,param_1,auStack_4);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* ==== FUN_080489b4 @ 080489b4 ==== */

void __regparm3 FUN_080489b4(undefined4 param_1)

{
  if (PTR___gmon_start___0805fa30 != (undefined *)0x0) {
    (*(code *)PTR___gmon_start___0805fa30)(param_1);
  }
  return;
}


/* ==== FUN_080489e0 @ 080489e0 ==== */

void FUN_080489e0(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  if (DAT_0805f00c == 0) {
    DAT_0805f00c = 0;
    iVar1 = *(int *)PTR_DAT_0805f008;
    puVar2 = (undefined4 *)PTR_DAT_0805f008;
    while (iVar1 != 0) {
      PTR_DAT_0805f008 = (undefined *)(puVar2 + 1);
      (*(code *)*puVar2)();
      puVar2 = (undefined4 *)PTR_DAT_0805f008;
      iVar1 = *(int *)PTR_DAT_0805f008;
    }
    PTR_DAT_0805f008 = (undefined *)puVar2;
    __deregister_frame_info(&cie_0805f700);
    DAT_0805f00c = 1;
  }
  return;
}


/* ==== FUN_08048a40 @ 08048a40 ==== */

void FUN_08048a40(void)

{
  return;
}


/* ==== FUN_08048a50 @ 08048a50 ==== */

void FUN_08048a50(void)

{
  __register_frame_info(&cie_0805f700,&DAT_0805fa4c);
  return;
}


/* ==== FUN_08048a80 @ 08048a80 ==== */

void FUN_08048a80(void)

{
  return;
}


/* ==== FUN_08048a90 @ 08048a90 ==== */

int FUN_08048a90(FILE *param_1,uint param_2)

{
  int iVar1;
  size_t sVar2;
  
  if (param_1 == stdin) {
    for (; 0x1fff < param_2; param_2 = param_2 - sVar2) {
      iVar1 = ferror(param_1);
      if (iVar1 != 0) break;
      sVar2 = fread(&DAT_0805fe80,1,0x2000,param_1);
    }
    if (param_2 != 0) {
      fread(&DAT_0805fe80,1,param_2,param_1);
    }
    iVar1 = ferror(param_1);
  }
  else {
    iVar1 = fseek(param_1,param_2,1);
  }
  return iVar1;
}


/* ==== FUN_08048b2c @ 08048b2c ==== */

undefined * FUN_08048b2c(char *param_1,int param_2)

{
  char *local_8;
  
  if (param_1 == (char *)0x0) {
    strcpy(&DAT_0805fa80,"stdin");
    return &DAT_0805fa80;
  }
  if ((param_2 == 0) && (local_8 = strrchr(param_1,0x2f), local_8 != (char *)0x0)) {
    local_8 = local_8 + 1;
  }
  else {
    local_8 = param_1;
  }
  strncpy(&DAT_0805fa80,local_8,0x3ff);
  return &DAT_0805fa80;
}


/* ==== FUN_08048ba8 @ 08048ba8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08048ba8(char *param_1,int param_2,undefined4 param_3)

{
  char *pcVar1;
  int iVar2;
  size_t sVar3;
  uint uVar4;
  uint local_64;
  int local_54;
  uint local_50;
  int local_4c;
  uint local_48;
  int local_44;
  int local_40;
  uint local_3c;
  ushort local_36;
  undefined4 local_34;
  short local_2a;
  FILE *local_10;
  
  if (param_1 == (char *)0x0) {
    local_10 = stdin;
  }
  else {
    local_10 = fopen(param_1,"rb");
  }
  if (local_10 == (FILE *)0x0) {
    pcVar1 = (char *)FUN_08048b2c(param_1,0);
    fprintf(stdout,"error: can\'t open file \'%s\'\n",pcVar1);
                    /* WARNING: Subroutine does not return */
    exit(1);
  }
  fread(&local_4c,0x24,1,local_10);
  iVar2 = ferror(local_10);
  if (iVar2 != 0) {
    fprintf(stdout,"error: can\'t read wave header\n");
                    /* WARNING: Subroutine does not return */
    exit(1);
  }
  if (((((local_4c != 0x46464952) || (local_44 != 0x45564157)) || (local_40 != 0x20746d66)) ||
      ((local_48 < local_3c || (local_36 == 0)))) || (local_2a != 0x10)) {
    fprintf(stdout,"error: file format is not supported\n");
                    /* WARNING: Subroutine does not return */
    exit(1);
  }
  if (0x10 < local_3c) {
    FUN_08048a90(local_10,local_3c - 0x10);
  }
  while ((sVar3 = fread(&local_54,8,1,local_10), sVar3 != 0 && (local_54 != 0x61746164))) {
    iVar2 = ferror(local_10);
    if (iVar2 != 0) {
      fprintf(stdout,"error: can\'t read from file\n\n");
                    /* WARNING: Subroutine does not return */
      exit(1);
    }
    FUN_08048a90(local_10,local_50);
  }
  uVar4 = param_2 * (uint)local_36 * 0x2000;
  local_64 = 0;
  pcVar1 = (char *)FUN_08048b2c(param_1,0);
  fprintf(stdout,
          "------------------------------------------------------------\nProcessing file:\t[%s]\n",
          pcVar1);
  while ((iVar2 = feof(local_10), iVar2 == 0 &&
         (sVar3 = fread(&DAT_0805fe80,2,0x2000,local_10), sVar3 != 0))) {
    local_64 = local_64 + sVar3 * 2;
    FUN_0804a044(param_3,&DAT_0805fe80,0x2000,local_34,local_36,&DAT_08063e80);
    if ((param_2 != 0) && (iVar2 = FUN_08048a90(local_10,uVar4), iVar2 == 0)) {
      if (uVar4 < local_50 - local_64) {
        local_64 = local_64 + uVar4;
      }
      else {
        local_64 = local_50;
      }
    }
    fprintf(stderr,"Data analysis:\t\t[%d%%]\r",
            (int)ROUND(_DAT_0805e270 * ((double)local_64 / (double)local_50)));
  }
  return;
}


/* ==== FUN_08048e8c @ 08048e8c ==== */

void FUN_08048e8c(char *param_1,int *param_2,int *param_3)

{
  char *__dest;
  
  __dest = calloc(1,0x404);
  if (__dest == (char *)0x0) {
    fprintf(stdout,"error: insufficient memory available\n\n");
                    /* WARNING: Subroutine does not return */
    exit(1);
  }
  strcpy(__dest,param_1);
  __dest[0x400] = '\0';
  __dest[0x401] = '\0';
  __dest[0x402] = '\0';
  __dest[0x403] = '\0';
  if (*param_2 == 0) {
    *param_3 = (int)__dest;
    *param_2 = (int)__dest;
  }
  else {
    *(char **)(*param_3 + 0x400) = __dest;
    *param_3 = (int)__dest;
  }
  return;
}


/* ==== FUN_08048f20 @ 08048f20 ==== */

void FUN_08048f20(void)

{
  void *__ptr;
  
  while (__ptr = DAT_0805f254, DAT_0805f254 != (void *)0x0) {
    DAT_0805f254 = *(void **)((int)DAT_0805f254 + 0x400);
    free(__ptr);
  }
  return;
}


/* ==== FUN_08048f60 @ 08048f60 ==== */

void FUN_08048f60(void)

{
  fprintf(stdout,
          "------------------------------------------------------------\nUsage:\tauCDtect [commands/options] (track.wav|*.wav)\n"
         );
  fprintf(stdout,
          "------------------------------------------------------------\ncommands:\n------------------------------------------------------------\n"
         );
  fprintf(stdout,"\t--\tread data from stdin\n");
  fprintf(stdout,"\t-d\tsummary conclusion for set of tracks\n");
  fprintf(stdout,"\t-v\tverbose mode\n");
  fprintf(stdout,"\t-h\tthis help\n");
  fprintf(stdout,
          "------------------------------------------------------------\noptions:\n------------------------------------------------------------\n"
         );
  fprintf(stdout,"\t-mS\tdetect mode S=[0..40], default 8\n");
  fprintf(stdout,"\t\t0 - slow and most accurate\n");
  fprintf(stdout,"\t\t40 - fast, but less accurate\n");
  fprintf(stdout,
          "------------------------------------------------------------\nFor more information please visit: http://www.true-audio.com\n\n"
         );
                    /* WARNING: Subroutine does not return */
  exit(0);
}


/* ==== FUN_08049064 @ 08049064 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_08049064(double *param_1)

{
  double dVar1;
  
  if (DAT_0805f25c != 0) {
    fprintf(stdout,"Detected average hi-boundary frequency: %e Hz\n",*param_1);
    fprintf(stdout,"Detected average lo-boundary frequency: %e Hz\n",param_1[1]);
    fprintf(stdout,"Detected average hi-cut frequency: %e Hz\n",param_1[3]);
    fprintf(stdout,"Detected average lo-cut frequency: %e Hz\n",param_1[4]);
    fprintf(stdout,"Maximum probablis boundary frequency: %e Hz\n",param_1[6]);
    fprintf(stdout,"Coefficient of nonlinearity of a phase: %e\n",param_1[7]);
    fprintf(stdout,"First order smothness: %e\n",param_1[9] / param_1[8]);
    fprintf(stdout,"Second order smothness: %e\n",param_1[0xb] / param_1[10]);
  }
  fprintf(stdout,"\n------------------------------------------------------------\n");
  if (0 < *(int *)(param_1 + 0x18)) {
    *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0x18) + -1;
  }
  dVar1 = param_1[0x15];
  if ((byte)(dVar1 < 0.0 | (byte)((ushort)((ushort)NAN(dVar1) << 10) >> 8) |
            (byte)((ushort)((ushort)(dVar1 == 0.0) << 0xe) >> 8)) == 0x40) {
    fprintf(stdout,"This track looks like MPEG with probability %d%%\n",
            (int)ROUND(_DAT_0805e890 * param_1[*(int *)(param_1 + 0x18) + 0x11]));
  }
  else {
    dVar1 = param_1[0x15];
    if ((byte)(dVar1 < 1.0 | (byte)((ushort)((ushort)NAN(dVar1) << 10) >> 8) |
              (byte)((ushort)((ushort)(dVar1 == 1.0) << 0xe) >> 8)) == 0x40) {
      fprintf(stdout,"This track looks like CDDA with probability %d%%\n",
              (int)ROUND(_DAT_0805e890 * param_1[*(int *)(param_1 + 0x18) + 0x11]));
    }
    else {
      fprintf(stdout,"Could not qualify the source of this track.\n");
    }
  }
  fprintf(stdout,"\n");
  return 0;
}


/* ==== FUN_080492a4 @ 080492a4 ==== */

/* WARNING: Removing unreachable block (ram,0x08049343) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_080492a4(int param_1,int param_2)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  double local_fc;
  undefined4 local_f4;
  int local_f0;
  int local_ec;
  void *local_e8;
  int local_e4;
  int local_e0;
  undefined1 local_dc [216];
  
  local_ec = 8;
  local_f0 = 0;
  fprintf(stdout,"auCDtect: CD records authenticity detector, version 0.8.2\n");
  fprintf(stdout,
          "Copyright (c) 2004 Oleg Berngardt. All rights reserved.\nCopyright (c) 2004 Alexander Djourik. All rights reserved.\n"
         );
  uVar2 = __builtin_new(0x1953c0);
  FUN_08049778(uVar2);
  local_f4 = uVar2;
  if (param_1 < 2) {
    FUN_08048f60();
  }
  else {
    local_e4 = 0;
    for (local_e0 = 1; local_e0 < param_1; local_e0 = local_e0 + 1) {
      if (**(char **)(param_2 + local_e0 * 4) == '-') {
        cVar1 = *(char *)(*(int *)(param_2 + local_e0 * 4) + 1);
        if (cVar1 == 'h') {
LAB_0804946c:
          FUN_08048f60();
        }
        else if (cVar1 < 'i') {
          if (cVar1 == '-') {
            local_f0 = 1;
          }
          else {
            if (cVar1 != 'd') goto LAB_0804946c;
            DAT_0805f260 = 1;
          }
        }
        else if (cVar1 == 'm') {
          if (*(char *)(*(int *)(param_2 + local_e0 * 4) + 2) != '\0') {
            local_ec = atoi((char *)(*(int *)(param_2 + local_e0 * 4) + 2));
          }
          if (0x28 < local_ec) {
            FUN_08048f60();
          }
        }
        else {
          if (cVar1 != 'v') goto LAB_0804946c;
          DAT_0805f25c = 1;
        }
      }
      else {
        FUN_08048e8c(*(undefined4 *)(param_2 + local_e0 * 4),&DAT_0805f254,&DAT_0805f258);
        local_e4 = local_e4 + 1;
      }
    }
  }
  if ((local_e4 != 0) && (local_f0 != 0)) {
    FUN_08048f60();
  }
  if (local_f0 == 0) {
    if (local_e4 == 0) {
      FUN_08048f60();
    }
    else {
      for (local_e8 = DAT_0805f254; local_e8 != (void *)0x0;
          local_e8 = *(void **)((int)local_e8 + 0x400)) {
        FUN_080497c4(local_f4);
        FUN_08048ba8(local_e8,local_ec,local_f4);
        FUN_0804aac0(local_f4,local_dc);
        FUN_08049064(local_dc);
      }
    }
    if (DAT_0805f260 != 0) {
      fprintf(stdout,
              "------------------------------------------------------------\nFinal Conclusion:\n------------------------------------------------------------\n"
             );
      iVar3 = FUN_0804c3c0(local_f4,&local_fc);
      if (iVar3 == 1) {
        fprintf(stdout,"These tracks looks like CDDA with probability %3d%%\n",
                (int)ROUND(_DAT_0805eab0 * local_fc));
      }
      else if (iVar3 < 2) {
        if (iVar3 == 0) {
          fprintf(stdout,"These tracks looks like MPEGs with probability %3d%%\n",
                  (int)ROUND(_DAT_0805eab0 * local_fc));
        }
      }
      else if (iVar3 == 2) {
        fprintf(stdout,"Could not qualify the source of these tracks.\n");
      }
      fprintf(stdout,"\n");
    }
    if (DAT_0805f254 != (void *)0x0) {
      free(DAT_0805f254);
    }
    if (DAT_0805f258 != (void *)0x0) {
      free(DAT_0805f258);
    }
  }
  else {
    FUN_080497c4(local_f4);
    FUN_08048ba8(0,local_ec,local_f4);
    FUN_0804aac0(local_f4,local_dc);
  }
  return 0;
}


/* ==== FUN_08049778 @ 08049778 ==== */

void FUN_08049778(int param_1)

{
  *(undefined4 *)(param_1 + 0x1953b8) = 0;
  *(undefined4 *)(param_1 + 0x1953bc) = 0x3ff00000;
  *(undefined4 *)(param_1 + 0x1953b0) = 0;
  *(undefined4 *)(param_1 + 0x1953b4) = 0x3ff00000;
  return;
}


/* ==== FUN_080497a4 @ 080497a4 ==== */

void FUN_080497a4(undefined4 param_1,uint param_2)

{
  if ((param_2 & 1) != 0) {
    __builtin_delete(param_1);
  }
  return;
}


/* ==== FUN_080497c4 @ 080497c4 ==== */

void FUN_080497c4(int param_1)

{
  int local_8;
  
  *(undefined4 *)(param_1 + 0x194f8c) = 1;
  *(undefined4 *)(param_1 + 0x194f88) = 1;
  *(undefined4 *)(param_1 + 0x194f90) = 0;
  *(undefined4 *)(param_1 + 0x194f84) = 0;
  *(undefined4 *)(param_1 + 0x194fa0) = 0;
  *(undefined4 *)(param_1 + 0x194f9c) = 0;
  *(undefined4 *)(param_1 + 0x194f98) = 0;
  for (local_8 = 0; local_8 < 0x2000; local_8 = local_8 + 1) {
    *(undefined4 *)(local_8 * 8 + 0x50004 + param_1) = 0;
    *(undefined4 *)(local_8 * 8 + 0x50008 + param_1) = 0x3ff00000;
  }
  memset((void *)(param_1 + 0x194fc8),0,0x1e0);
  memset((void *)(param_1 + 0x184f84),0,0x8000);
  memset((void *)(param_1 + 0x18cf84),0,0x8000);
  memset((void *)(param_1 + 0x60004),0,240000);
  memset((void *)(param_1 + 0x9a984),0,240000);
  memset((void *)(param_1 + 0xd5304),0,240000);
  memset((void *)(param_1 + 0x10fc84),0,240000);
  memset((void *)(param_1 + 0x14a604),0,240000);
  *(undefined4 *)(param_1 + 0x194fc0) = 0;
  *(undefined4 *)(param_1 + 0x194fc4) = 0;
  *(undefined4 *)(param_1 + 0x194fb8) = 0;
  *(undefined4 *)(param_1 + 0x194fbc) = 0;
  *(undefined4 *)(param_1 + 0x194fb0) = 0;
  *(undefined4 *)(param_1 + 0x194fb4) = 0;
  *(undefined4 *)(param_1 + 0x194fa8) = 0;
  *(undefined4 *)(param_1 + 0x194fac) = 0;
  *(undefined4 *)(param_1 + 0x1953a0) = 0;
  *(undefined4 *)(param_1 + 0x1953a4) = 0;
  *(undefined4 *)(param_1 + 0x195398) = 0;
  *(undefined4 *)(param_1 + 0x19539c) = 0;
  *(undefined4 *)(param_1 + 0x195390) = 0;
  *(undefined4 *)(param_1 + 0x195394) = 0;
  *(undefined4 *)(param_1 + 0x195388) = 0;
  *(undefined4 *)(param_1 + 0x19538c) = 0;
  *(undefined4 *)(param_1 + 0x1953a8) = 0;
  *(undefined4 *)(param_1 + 0x1953ac) = 0x40240000;
  return;
}


/* ==== FUN_080499f0 @ 080499f0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080499f0(int param_1,int param_2,undefined4 *param_3,int param_4)

{
  undefined4 *puVar1;
  double dVar2;
  double local_34;
  double local_24;
  undefined4 local_1c;
  undefined4 uStack_18;
  int local_10;
  
  local_24 = 0.0;
  memset(param_3,0,0x20000);
  *(undefined4 *)(param_1 + 0x194f9c) = 0;
  local_1c = 0;
  uStack_18 = 0;
  for (local_10 = 0; local_10 < param_4; local_10 = local_10 + 1) {
    dVar2 = *(double *)(param_2 + local_10 * 8);
    if (((byte)(dVar2 < _DAT_0805eac0 |
                (byte)((ushort)((ushort)(NAN(dVar2) || NAN(_DAT_0805eac0)) << 10) >> 8) |
               (byte)((ushort)((ushort)(dVar2 == _DAT_0805eac0) << 0xe) >> 8)) == 0x40) ||
       (dVar2 = *(double *)(param_2 + local_10 * 8),
       (byte)(dVar2 < _DAT_0805eac8 |
              (byte)((ushort)((ushort)(NAN(dVar2) || NAN(_DAT_0805eac8)) << 10) >> 8) |
             (byte)((ushort)((ushort)(dVar2 == _DAT_0805eac8) << 0xe) >> 8)) == 0x40)) {
      if (local_10 == 0) {
        local_34 = 0.0;
      }
      else {
        local_34 = *(double *)(param_2 + local_10 * 8) - 1.0;
      }
      *(double *)(param_2 + local_10 * 8) = local_34;
      *(int *)(param_1 + 0x194f98) = *(int *)(param_1 + 0x194f98) + 1;
    }
    *(double *)(param_3 + local_10 * 4) =
         *(double *)(param_2 + local_10 * 8) - (double)CONCAT44(uStack_18,local_1c);
    dVar2 = *(double *)(param_3 + local_10 * 4);
    if ((((byte)(dVar2 < 0.0 | (byte)((ushort)((ushort)NAN(dVar2) << 10) >> 8) |
                (byte)((ushort)((ushort)(dVar2 == 0.0) << 0xe) >> 8)) == 0x40) && (0 < local_10)) &&
       (*(int *)(param_1 + 0x194f88) != 0)) {
      *(int *)(param_1 + 0x194f9c) = *(int *)(param_1 + 0x194f9c) + 1;
      *(int *)(param_1 + 0x194fa0) = *(int *)(param_1 + 0x194fa0) + 1;
    }
    param_3[local_10 * 4 + 2] = 0;
    param_3[local_10 * 4 + 3] = 0;
    puVar1 = (undefined4 *)(param_2 + local_10 * 8);
    local_1c = *puVar1;
    uStack_18 = puVar1[1];
    if (0 < local_10) {
      local_24 = local_24 +
                 *(double *)(param_3 + local_10 * 4) * *(double *)(param_3 + local_10 * 4);
    }
  }
  if ((*(int *)(param_1 + 0x194f8c) != 0) && (0.0 < local_24)) {
    dVar2 = sqrt(local_24 / (double)(param_4 + -1));
    dVar2 = _DAT_0805ead0 / dVar2;
    for (local_10 = 0; local_10 < param_4; local_10 = local_10 + 1) {
      *(double *)(param_3 + local_10 * 4) = *(double *)(param_3 + local_10 * 4) * dVar2;
    }
  }
  *param_3 = 0;
  param_3[1] = 0;
  return;
}


/* ==== FUN_08049c60 @ 08049c60 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08049c60(undefined4 param_1,int param_2,int param_3,int param_4)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  int *piVar6;
  longdouble lVar7;
  int aiStack_3c [4];
  undefined *puStack_2c;
  int iStack_28;
  undefined4 uStack_24;
  int local_18;
  uint local_14;
  
  for (local_14 = 0; (int)local_14 < param_4; local_14 = local_14 + 1) {
    puVar5 = (undefined4 *)(param_2 + local_14 * 0x10);
    uVar2 = puVar5[1];
    *(undefined4 *)(&DAT_08083e80 + local_14 * 8) = *puVar5;
    *(undefined4 *)(&DAT_08083e84 + local_14 * 8) = uVar2;
  }
  uStack_24 = 1;
  iStack_28 = param_4;
  puStack_2c = &DAT_08083e80;
  aiStack_3c[3] = 0x8049cc2;
  FUN_0805d3e4();
  local_18 = param_4 >> 1;
  for (local_14 = 0; (int)local_14 < local_18; local_14 = local_14 + 1) {
    *(double *)(param_2 + local_14 * 0x10) =
         (*(double *)(&DAT_08083e80 + (local_14 + local_18) * 8) +
         *(double *)(&DAT_08083e80 + (local_18 - local_14) * 8)) / _DAT_0805ead8;
    *(double *)(param_2 + 8 + local_14 * 0x10) =
         (*(double *)(&DAT_08083e80 + (local_14 + local_18) * 8) -
         *(double *)(&DAT_08083e80 + (local_18 - local_14) * 8)) / _DAT_0805ead8;
  }
  for (local_14 = 1; (int)local_14 < param_4 / 2; local_14 = local_14 + 1) {
    iVar3 = (param_4 - local_14) * 0x10;
    puVar5 = (undefined4 *)(param_2 + local_14 * 0x10);
    uVar2 = puVar5[1];
    *(undefined4 *)(param_2 + iVar3) = *puVar5;
    *(undefined4 *)(param_2 + 4 + iVar3) = uVar2;
    iVar3 = (param_4 - local_14) * 0x10;
    puVar5 = (undefined4 *)(param_2 + 8 + local_14 * 0x10);
    uVar1 = puVar5[1];
    *(undefined4 *)(param_2 + 8 + iVar3) = *puVar5;
    *(uint *)(param_2 + 0xc + iVar3) = uVar1 ^ 0x80000000;
  }
  for (local_14 = 0; (int)local_14 < param_4; local_14 = local_14 + 1) {
    if ((local_14 & 1) == 0) {
      puVar5 = (undefined4 *)(param_2 + 8 + local_14 * 0x10);
      uVar1 = puVar5[1];
      *(undefined4 *)(param_2 + 8 + local_14 * 0x10) = *puVar5;
      *(uint *)(param_2 + 0xc + local_14 * 0x10) = uVar1 ^ 0x80000000;
    }
    else {
      puVar5 = (undefined4 *)(param_2 + local_14 * 0x10);
      uVar1 = puVar5[1];
      *(undefined4 *)(param_2 + local_14 * 0x10) = *puVar5;
      *(uint *)(param_2 + 4 + local_14 * 0x10) = uVar1 ^ 0x80000000;
    }
  }
  iVar3 = (param_4 / 2) * 8;
  *(undefined4 *)(param_3 + iVar3) = 0;
  *(undefined4 *)(param_3 + 4 + iVar3) = 0;
  for (local_14 = 0; (int)local_14 < param_4 / 2; local_14 = local_14 + 1) {
    puVar5 = (undefined4 *)((param_4 / 2 - local_14) * 0x10 + param_2 + -0x10);
    piVar6 = aiStack_3c;
    for (iVar3 = 4; iVar3 != 0; iVar3 = iVar3 + -1) {
      *piVar6 = *puVar5;
      puVar5 = puVar5 + 1;
      piVar6 = piVar6 + 1;
    }
    lVar7 = (longdouble)FUN_0804c5d8();
    *(double *)(param_3 + local_14 * 8) = (double)lVar7;
    iVar3 = (param_4 - local_14) * 8 + param_3;
    iVar4 = (param_4 / 2 - local_14) * 8 + param_3;
    uVar2 = *(undefined4 *)(iVar4 + -4);
    *(undefined4 *)(iVar3 + -8) = *(undefined4 *)(iVar4 + -8);
    *(undefined4 *)(iVar3 + -4) = uVar2;
  }
  for (local_14 = 1; (int)local_14 < param_4 / 2; local_14 = local_14 + 1) {
    puVar5 = (undefined4 *)((param_4 / 2 - local_14) * 0x10 + param_2 + -0x10);
    piVar6 = aiStack_3c;
    for (iVar3 = 4; iVar3 != 0; iVar3 = iVar3 + -1) {
      *piVar6 = *puVar5;
      puVar5 = puVar5 + 1;
      piVar6 = piVar6 + 1;
    }
    lVar7 = (longdouble)FUN_0804c5d8();
    *(double *)(param_3 + local_14 * 8) = (double)lVar7;
    iVar4 = (param_4 - local_14) * 8;
    iVar3 = (param_4 / 2 - local_14) * 8 + param_3;
    uVar2 = *(undefined4 *)(iVar3 + -4);
    *(undefined4 *)(param_3 + iVar4) = *(undefined4 *)(iVar3 + -8);
    *(undefined4 *)(param_3 + 4 + iVar4) = uVar2;
  }
  return;
}


/* ==== FUN_08049fe4 @ 08049fe4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_08049fe4(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  int local_8;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else {
    for (local_8 = 0; local_8 < 0x1000; local_8 = local_8 + 1) {
      *(double *)(param_2 + local_8 * 8) =
           ((_DAT_0805eae0 * (double)local_8) / _DAT_0805eae8) / _DAT_0805eaf0;
    }
    uVar1 = 0x1000;
  }
  return uVar1;
}


/* ==== FUN_0804a044 @ 0804a044 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0804a044(int param_1,int param_2,int param_3,int param_4,uint param_5,int param_6)

{
  double dVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  double dVar6;
  double local_f4;
  undefined4 local_c4;
  undefined4 uStack_c0;
  double local_bc;
  int local_b0;
  double local_ac;
  undefined8 local_a4;
  undefined4 local_9c;
  undefined4 uStack_98;
  double local_94;
  undefined8 local_8c;
  uint local_80;
  uint local_7c;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  undefined4 local_4c;
  undefined4 uStack_48;
  undefined4 local_44;
  undefined4 uStack_40;
  undefined4 local_3c;
  undefined4 uStack_38;
  undefined4 local_34;
  undefined4 uStack_30;
  undefined4 local_2c;
  undefined4 uStack_28;
  undefined4 local_24;
  undefined4 uStack_20;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined4 local_14;
  undefined4 uStack_10;
  
  local_bc = 0.0;
  local_c4 = 0;
  uStack_c0 = 0;
  if (param_3 == 0x2000) {
    for (local_7c = 0; local_7c < param_5; local_7c = local_7c + 1) {
      uVar3 = FUN_0804c668(local_7c * 2 + param_2,0x2000 - local_7c,param_5,param_1 + 4,&local_c4);
      FUN_080499f0(param_1,param_1 + 4,param_1 + 0x10004,uVar3);
      FUN_08049c60(param_1,param_1 + 0x10004,param_1 + 0x40004,0x2000);
      if (param_6 != 0) {
        for (local_80 = 0; local_80 < 0x1000; local_80 = local_80 + 1) {
          local_f4 = *(double *)(local_80 * 8 + 0x40004 + param_1);
          if (local_80 == 0) {
            local_f4 = local_f4 * 0.0;
          }
          else {
            local_f4 = local_f4 * (1.0 / (double)local_80);
          }
          *(double *)(param_6 + (local_7c * 0x1000 + local_80) * 8) = local_f4;
          dVar6 = log10(_DAT_0805eaf8 + *(double *)(param_6 + (local_7c * 0x1000 + local_80) * 8));
          *(double *)(local_80 * 8 + 0x184f84 + param_1) =
               *(double *)(local_80 * 8 + 0x184f84 + param_1) + dVar6;
          *(double *)(local_80 * 8 + 0x18cf84 + param_1) =
               *(double *)(local_80 * 8 + 0x18cf84 + param_1) + dVar6 * dVar6;
          if (local_80 == 0) {
            *(int *)(param_1 + 0x194f84) = *(int *)(param_1 + 0x194f84) + 1;
          }
        }
      }
    }
    if ((*(int *)(param_1 + 0x194f9c) < 0xfa1) || (*(int *)(param_1 + 0x194f88) == 0)) {
      local_bc = local_bc + (double)CONCAT44(uStack_c0,local_c4);
      local_c4 = 0;
      uStack_c0 = 0;
      local_9c = 0;
      uStack_98 = 0;
      local_ac = 0.0;
      local_a4 = 0.0;
      for (local_7c = 0x1e70; (int)local_7c < 0x1fff; local_7c = local_7c + 1) {
        dVar6 = atan2((double)CONCAT44(*(undefined4 *)(local_7c * 0x10 + 0x10008 + param_1),
                                       *(undefined4 *)(local_7c * 0x10 + 0x10004 + param_1)),
                      (double)CONCAT44(*(undefined4 *)(local_7c * 0x10 + 0x10010 + param_1),
                                       *(undefined4 *)(local_7c * 0x10 + 0x1000c + param_1)));
        local_94 = dVar6 - (double)CONCAT44(uStack_98,local_9c);
        local_a4 = local_a4 + local_94 * local_94;
        local_ac = local_ac + local_94;
        local_8c._0_4_ = SUB84(dVar6,0);
        local_8c._4_4_ = (undefined4)((ulonglong)dVar6 >> 0x20);
        local_9c = (undefined4)local_8c;
        uStack_98 = local_8c._4_4_;
        local_8c = dVar6;
      }
      dVar6 = sqrt((local_a4 - local_ac * local_ac) / _DAT_0805eb00);
      local_b0 = (int)ROUND(_DAT_0805eb10 * (dVar6 / _DAT_0805eb08)) + 2;
      if ((-1 < local_b0) && (local_b0 < 0x1e)) {
        *(double *)(local_b0 * 8 + 0x194fc8 + param_1) =
             *(double *)(local_b0 * 8 + 0x194fc8 + param_1) + 1.0;
      }
      if (0.0 < dVar6) {
        *(double *)(param_1 + 0x195390) = *(double *)(param_1 + 0x195390) + 1.0 / dVar6;
        *(double *)(param_1 + 0x1953a0) = *(double *)(param_1 + 0x1953a0) + 1.0;
        *(double *)(param_1 + 0x195388) = *(double *)(param_1 + 0x195388) + dVar6;
        *(double *)(param_1 + 0x195398) = *(double *)(param_1 + 0x195398) + 1.0;
      }
      if (((byte)(dVar6 < 0.0 | (byte)((ushort)((ushort)NAN(dVar6) << 10) >> 8) |
                 (byte)((ushort)((ushort)(dVar6 == 0.0) << 0xe) >> 8)) != 0x40) &&
         (dVar1 = *(double *)(param_1 + 0x1953a8),
         (byte)(dVar6 < dVar1 | (byte)((ushort)((ushort)(NAN(dVar6) || NAN(dVar1)) << 10) >> 8) |
               (byte)((ushort)((ushort)(dVar6 == dVar1) << 0xe) >> 8)) == 1)) {
        local_a4._0_4_ = SUB84(dVar6,0);
        local_a4._4_4_ = (undefined4)((ulonglong)dVar6 >> 0x20);
        *(undefined4 *)(param_1 + 0x1953a8) = (undefined4)local_a4;
        *(undefined4 *)(param_1 + 0x1953ac) = local_a4._4_4_;
      }
      local_a4 = dVar6;
      for (local_7c = 0; (int)local_7c < 0x2000; local_7c = local_7c + 1) {
        dVar6 = log(*(double *)(local_7c * 8 + 0x40004 + param_1) + 1.0);
        *(double *)(local_7c * 8 + 0x30004 + param_1) = dVar6;
      }
      local_5c = 0;
      local_58 = 0;
      local_54 = 0;
      local_50 = 0;
      for (local_7c = 0x1fff; 0x10c8 < (int)local_7c; local_7c = local_7c + -1) {
        local_1c = 0;
        uStack_18 = 0;
        local_14 = 0;
        uStack_10 = 0;
        local_4c = 0;
        uStack_48 = 0;
        local_44 = 0;
        uStack_40 = 0;
        local_3c = 0;
        uStack_38 = 0;
        local_34 = 0;
        uStack_30 = 0;
        local_2c = 0;
        uStack_28 = 0;
        local_24 = 0;
        uStack_20 = 0;
        for (local_80 = 0; local_80 < 100; local_80 = local_80 + 1) {
          iVar4 = (local_7c - local_80) * 8;
          uVar3 = *(undefined4 *)(iVar4 + 0x30008 + param_1);
          uVar2 = *(undefined4 *)(iVar4 + 0x30004 + param_1);
          if (local_80 == 0) {
LAB_0804a69c:
            local_1c = uVar2;
            uStack_18 = uVar3;
          }
          else {
            dVar6 = (double)CONCAT44(uStack_18,local_1c);
            dVar1 = (double)CONCAT44(uVar3,uVar2);
            if ((byte)(dVar6 < dVar1 |
                       (byte)((ushort)((ushort)(NAN(dVar6) || NAN(dVar1)) << 10) >> 8) |
                      (byte)((ushort)((ushort)(dVar6 == dVar1) << 0xe) >> 8)) == 1)
            goto LAB_0804a69c;
          }
          if ((local_80 == 0) ||
             ((double)CONCAT44(uVar3,uVar2) < (double)CONCAT44(uStack_10,local_14))) {
            local_14 = uVar2;
            uStack_10 = uVar3;
          }
          iVar4 = (local_7c - local_80) * 8;
          uVar3 = *(undefined4 *)(iVar4 + 0x2ff40 + param_1);
          uVar2 = *(undefined4 *)(iVar4 + 0x2ff3c + param_1);
          if (local_80 == 0) {
LAB_0804a710:
            local_2c = uVar2;
            uStack_28 = uVar3;
          }
          else {
            dVar6 = (double)CONCAT44(uStack_28,local_2c);
            dVar1 = (double)CONCAT44(uVar3,uVar2);
            if ((byte)(dVar6 < dVar1 |
                       (byte)((ushort)((ushort)(NAN(dVar6) || NAN(dVar1)) << 10) >> 8) |
                      (byte)((ushort)((ushort)(dVar6 == dVar1) << 0xe) >> 8)) == 1)
            goto LAB_0804a710;
          }
          if ((local_80 == 0) ||
             ((double)CONCAT44(uVar3,uVar2) < (double)CONCAT44(uStack_20,local_24))) {
            local_24 = uVar2;
            uStack_20 = uVar3;
          }
          iVar4 = (local_7c - local_80) * 8;
          uVar3 = *(undefined4 *)(iVar4 + 0x40008 + param_1);
          uVar2 = *(undefined4 *)(iVar4 + 0x40004 + param_1);
          if (local_80 == 0) {
LAB_0804a784:
            local_3c = uVar2;
            uStack_38 = uVar3;
          }
          else {
            dVar6 = (double)CONCAT44(uStack_38,local_3c);
            dVar1 = (double)CONCAT44(uVar3,uVar2);
            if ((byte)(dVar6 < dVar1 |
                       (byte)((ushort)((ushort)(NAN(dVar6) || NAN(dVar1)) << 10) >> 8) |
                      (byte)((ushort)((ushort)(dVar6 == dVar1) << 0xe) >> 8)) == 1)
            goto LAB_0804a784;
          }
          if ((local_80 == 0) ||
             ((double)CONCAT44(uVar3,uVar2) < (double)CONCAT44(uStack_30,local_34))) {
            local_34 = uVar2;
            uStack_30 = uVar3;
          }
          iVar4 = (local_7c - local_80) * 8;
          uVar3 = *(undefined4 *)(iVar4 + 0x3ff40 + param_1);
          uVar2 = *(undefined4 *)(iVar4 + 0x3ff3c + param_1);
          if (local_80 == 0) {
LAB_0804a7f8:
            local_4c = uVar2;
            uStack_48 = uVar3;
          }
          else {
            dVar6 = (double)CONCAT44(uStack_48,local_4c);
            dVar1 = (double)CONCAT44(uVar3,uVar2);
            if ((byte)(dVar6 < dVar1 |
                       (byte)((ushort)((ushort)(NAN(dVar6) || NAN(dVar1)) << 10) >> 8) |
                      (byte)((ushort)((ushort)(dVar6 == dVar1) << 0xe) >> 8)) == 1)
            goto LAB_0804a7f8;
          }
          if ((local_80 == 0) ||
             ((double)CONCAT44(uVar3,uVar2) < (double)CONCAT44(uStack_40,local_44))) {
            local_44 = uVar2;
            uStack_40 = uVar3;
          }
        }
        if ((_DAT_0805eb18 *
             ((double)CONCAT44(uStack_18,local_1c) - (double)CONCAT44(uStack_10,local_14)) <
             ABS((double)CONCAT44(uStack_28,local_2c) - (double)CONCAT44(uStack_20,local_24))) &&
           (local_50 == 0)) {
          local_50 = local_7c;
        }
        if ((_DAT_0805eb20 *
             ((double)CONCAT44(uStack_18,local_1c) - (double)CONCAT44(uStack_10,local_14)) <
             ABS((double)CONCAT44(uStack_28,local_2c) - (double)CONCAT44(uStack_20,local_24))) &&
           (local_54 == 0)) {
          local_54 = local_7c;
        }
        if ((_DAT_0805eb28 *
             ((double)CONCAT44(uStack_38,local_3c) - (double)CONCAT44(uStack_30,local_34)) <
             ABS((double)CONCAT44(uStack_48,local_4c) - (double)CONCAT44(uStack_40,local_44))) &&
           (local_58 == 0)) {
          local_58 = local_7c;
        }
        if ((_DAT_0805eb30 *
             ((double)CONCAT44(uStack_38,local_3c) - (double)CONCAT44(uStack_30,local_34)) <
             ABS((double)CONCAT44(uStack_48,local_4c) - (double)CONCAT44(uStack_40,local_44))) &&
           (local_5c == 0)) {
          local_5c = local_7c;
        }
        if (((local_50 != 0) && (local_54 != 0)) && (local_58 != 0)) break;
      }
      if (local_50 != 0) {
        uVar5 = (uint)((local_50 + -0x100a) * param_4) >> 0xd;
        *(double *)(uVar5 * 8 + 0x60004 + param_1) =
             *(double *)(uVar5 * 8 + 0x60004 + param_1) + 1.0;
        *(double *)(param_1 + 0x194fa8) = *(double *)(param_1 + 0x194fa8) + 1.0;
      }
      if (local_54 != 0) {
        uVar5 = (uint)((local_54 + -0x100a) * param_4) >> 0xd;
        *(double *)(uVar5 * 8 + 0x9a984 + param_1) =
             *(double *)(uVar5 * 8 + 0x9a984 + param_1) + 1.0;
        *(double *)(param_1 + 0x194fb0) = *(double *)(param_1 + 0x194fb0) + 1.0;
      }
      if (local_58 != 0) {
        uVar5 = (uint)((local_58 + -0x100a) * param_4) >> 0xd;
        *(double *)(uVar5 * 8 + 0xd5304 + param_1) =
             *(double *)(uVar5 * 8 + 0xd5304 + param_1) + 1.0;
        *(double *)(param_1 + 0x194fb8) = *(double *)(param_1 + 0x194fb8) + 1.0;
      }
      if (local_5c != 0) {
        uVar5 = (uint)((local_5c + -0x100a) * param_4) >> 0xd;
        *(double *)(uVar5 * 8 + 0x10fc84 + param_1) =
             *(double *)(uVar5 * 8 + 0x10fc84 + param_1) + 1.0;
        *(double *)(param_1 + 0x194fc0) = *(double *)(param_1 + 0x194fc0) + 1.0;
      }
      uVar3 = 1;
    }
    else {
      uVar3 = 0;
    }
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}


/* ==== FUN_0804aac0 @ 0804aac0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0804aac0(int *param_1,undefined4 *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  longdouble lVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  undefined4 uStack_6f754;
  uint uStack_6f750;
  double dStack_6f744;
  double dStack_6f73c;
  double dStack_6f734;
  double dStack_6f724;
  double dStack_6f714;
  int iStack_6f6f0;
  int iStack_6f6ec;
  int iStack_6f6e8;
  undefined4 uStack_6f6e4;
  undefined4 uStack_6f6e0;
  undefined8 uStack_6f6dc;
  undefined8 uStack_6f6bc;
  undefined8 uStack_6ed5c;
  undefined4 uStack_676b8;
  double adStack_676b4 [299];
  undefined8 uStack_66d5c;
  undefined8 uStack_5f6bc;
  undefined8 uStack_5ed5c;
  undefined8 uStack_576bc;
  undefined8 uStack_56d5c;
  undefined4 uStack_4f6bc;
  undefined4 uStack_4f6b8;
  undefined4 uStack_4f6b4;
  undefined4 uStack_4f6b0;
  undefined4 uStack_4f6ac;
  undefined4 uStack_4f6a8;
  double dStack_4f6a4;
  undefined4 uStack_4f69c;
  undefined4 uStack_4f698;
  int iStack_4f690;
  undefined4 uStack_4f68c;
  undefined4 uStack_4f688;
  undefined4 uStack_4f684;
  undefined4 uStack_4f680;
  undefined4 uStack_4f67c;
  undefined4 uStack_4f678;
  undefined4 uStack_4f674;
  undefined4 uStack_4f670;
  undefined4 uStack_4f66c;
  undefined4 uStack_4f668;
  int iStack_4f664;
  int iStack_4f660;
  double dStack_4f65c;
  double dStack_4f654;
  undefined4 uStack_4f594;
  uint uStack_4f590;
  double dStack_4f58c;
  int iStack_4f584;
  int iStack_4f580;
  undefined8 uStack_4f57c;
  undefined8 uStack_4f574;
  undefined1 auStack_4f56c [8];
  undefined1 auStack_4f564 [8];
  undefined8 uStack_4f55c;
  int iStack_4f554;
  int iStack_4f550;
  double dStack_4f54c;
  int iStack_4f544;
  uint uStack_4f540;
  undefined8 uStack_4f53c;
  undefined1 auStack_4eefc [1600];
  undefined1 auStack_4e8bc [1600];
  undefined8 uStack_4e27c;
  double local_7c;
  double local_74;
  double local_6c;
  double local_64;
  undefined8 local_5c;
  undefined8 local_54;
  undefined8 local_4c;
  undefined8 local_44;
  int local_30;
  
  dStack_4f58c = 1.0;
  iStack_4f690 = 2;
  dStack_4f6a4 = 0.0;
  uStack_4f6ac = 0;
  uStack_4f6a8 = 0;
  uStack_4f6b4 = 0;
  uStack_4f6b0 = 0;
  memset(param_2,0,0xc4);
  for (local_30 = 0; local_30 < 0x3c; local_30 = local_30 + 1) {
    dVar5 = log(*(double *)(param_1 + local_30 * 2 + 0x653f2) + 1.0);
    *(double *)(param_1 + local_30 * 2 + 0x653f2) = dVar5;
  }
  for (local_30 = 0x3b; 0 < local_30; local_30 = local_30 + -1) {
    dVar5 = sqrt(*(double *)(param_1 + local_30 * 2 + 0x653f2) *
                 *(double *)(param_1 + local_30 * 2 + 0x653f0));
    *(double *)(param_1 + local_30 * 2 + 0x653f2) = dVar5;
  }
  local_30 = 0;
  while ((iVar1 = local_30, local_30 < 0x3c &&
         (*(double *)(param_1 + local_30 * 2 + 0x653f2) <= 0.0))) {
    local_30 = local_30 + 1;
  }
  local_30 = 0x3b;
  while ((iVar2 = local_30, -1 < local_30 && (*(double *)(param_1 + local_30 * 2 + 0x653f2) <= 0.0))
        ) {
    local_30 = local_30 + -1;
  }
  for (local_30 = 0; local_30 < 5; local_30 = local_30 + 1) {
    for (uStack_4f540 = 0; uStack_4f540 < 5; uStack_4f540 = uStack_4f540 + 1) {
      iVar3 = (local_30 * 200 + uStack_4f540) * 8;
      *(undefined4 *)(auStack_4e8bc + iVar3 + 0x640) = 0;
      *(undefined4 *)(auStack_4e8bc + iVar3 + 0x644) = 0;
    }
    *(undefined4 *)(&uStack_4f53c + local_30) = 0;
    *(undefined4 *)((int)&uStack_4f53c + local_30 * 8 + 4) = 0;
  }
  for (iStack_4f544 = iVar1; iStack_4f544 <= iVar2; iStack_4f544 = iStack_4f544 + 1) {
    iStack_4f550 = param_1[iStack_4f544 * 2 + 0x653f3];
    iStack_4f554 = param_1[iStack_4f544 * 2 + 0x653f2];
    dStack_4f54c = (double)(iStack_4f544 - iVar1);
    for (local_30 = 0; local_30 < 5; local_30 = local_30 + 1) {
      for (uStack_4f540 = 0; uStack_4f540 < 5; uStack_4f540 = uStack_4f540 + 1) {
        dVar5 = pow(dStack_4f54c,(double)local_30);
        dVar6 = pow(dStack_4f54c,(double)uStack_4f540);
        *(double *)(auStack_4e8bc + (local_30 * 200 + uStack_4f540) * 8 + 0x640) =
             *(double *)(auStack_4e8bc + (local_30 * 200 + uStack_4f540) * 8 + 0x640) +
             dVar6 * dVar5 * (double)CONCAT44(iStack_4f550,iStack_4f554);
      }
      dVar5 = pow(dStack_4f54c,(double)local_30);
      (&uStack_4f53c)[local_30] =
           (double)(&uStack_4f53c)[local_30] +
           dVar5 * (double)CONCAT44(iStack_4f550,iStack_4f554) *
                   (double)CONCAT44(iStack_4f550,iStack_4f554);
    }
  }
  FUN_0805ce20(&uStack_4e27c);
  FUN_0805d324(&uStack_4e27c,auStack_4e8bc,auStack_4eefc,&uStack_4f53c,5);
  for (local_30 = 0; local_30 < 0x3c; local_30 = local_30 + 1) {
    param_1[local_30 * 2 + 0x6546a] = 0;
    param_1[local_30 * 2 + 0x6546b] = 0;
  }
  for (iStack_4f544 = iVar1; iStack_4f544 <= iVar2; iStack_4f544 = iStack_4f544 + 1) {
    dStack_4f54c = (double)(iStack_4f544 - iVar1);
    uStack_4f574 = 0.0;
    for (local_30 = 0; local_30 < 5; local_30 = local_30 + 1) {
      dVar5 = pow(dStack_4f54c,(double)local_30);
      uStack_4f574 = uStack_4f574 + dVar5 * (double)(&uStack_4f53c)[local_30];
    }
    param_1[iStack_4f544 * 2 + 0x6546a] = (int)uStack_4f574;
    param_1[iStack_4f544 * 2 + 0x6546b] = uStack_4f574._4_4_;
  }
  do {
    iStack_4f544 = iVar1 + 1;
    if (iVar2 <= iStack_4f544) break;
    iVar1 = iStack_4f544;
  } while ((*(double *)(param_1 + iStack_4f544 * 2 + 0x6546a) <
            *(double *)(param_1 + iStack_4f544 * 2 + 0x65468)) ||
          (*(double *)(param_1 + iStack_4f544 * 2 + 0x6546a) <
           *(double *)(param_1 + iStack_4f544 * 2 + 0x6546c)));
  local_7c = 0.0;
  local_5c = 0.0;
  local_74 = 0.0;
  local_54 = 0.0;
  local_6c = 0.0;
  local_4c = 0.0;
  local_64 = 0.0;
  local_44 = 0.0;
  for (local_30 = 100; local_30 < 30000; local_30 = local_30 + 1) {
    local_44 = local_44 + (double)local_30 * *(double *)(param_1 + local_30 * 2 + 0x18001);
    local_64 = local_64 + *(double *)(param_1 + local_30 * 2 + 0x18001);
    local_4c = local_4c + (double)local_30 * *(double *)(param_1 + local_30 * 2 + 0x26a61);
    local_6c = local_6c + *(double *)(param_1 + local_30 * 2 + 0x26a61);
    local_54 = local_54 + (double)local_30 * *(double *)(param_1 + local_30 * 2 + 0x354c1);
    local_74 = local_74 + *(double *)(param_1 + local_30 * 2 + 0x354c1);
    local_5c = local_5c + (double)local_30 * *(double *)(param_1 + local_30 * 2 + 0x43f21);
    local_7c = local_7c + *(double *)(param_1 + local_30 * 2 + 0x43f21);
  }
  if (0.0 < local_64) {
    local_44 = local_44 / local_64;
  }
  if (0.0 < local_6c) {
    local_4c = local_4c / local_6c;
  }
  if (0.0 < local_74) {
    local_54 = local_54 / local_74;
  }
  if (0.0 < local_7c) {
    local_5c = local_5c / local_7c;
  }
  for (local_30 = 0x65; local_30 < 0x74cc; local_30 = local_30 + 1) {
    if (local_30 == 0x65) {
      for (uStack_4f540 = 0; uStack_4f540 < 200; uStack_4f540 = uStack_4f540 + 1) {
        if (uStack_4f540 == 0) {
          param_1[0x52a4b] = param_1[0x18003];
          param_1[0x52a4c] = param_1[0x18004];
        }
        else {
          *(double *)(param_1 + 0x52a4b) =
               *(double *)(param_1 + 0x52a4b) +
               *(double *)(param_1 + (uStack_4f540 + 1) * 2 + 0x18001);
        }
      }
    }
    else {
      *(double *)(param_1 + local_30 * 2 + 0x52981) =
           (*(double *)(param_1 + local_30 * 2 + 0x5297f) -
           *(double *)(param_1 + local_30 * 2 + 0x17f37)) +
           *(double *)(param_1 + local_30 * 2 + 0x180c7);
    }
  }
  iStack_4f584 = 0;
  iStack_4f580 = 0;
  uStack_4f57c = 0.0;
  for (local_30 = 0x65; local_30 < 0x74cc; local_30 = local_30 + 1) {
    dVar6 = (double)CONCAT44(iStack_4f580,iStack_4f584);
    dVar5 = *(double *)(param_1 + local_30 * 2 + 0x52981);
    if ((byte)((dVar6 < dVar5 | (byte)((ushort)((ushort)(NAN(dVar6) || NAN(dVar5)) << 10) >> 8) |
               (byte)((ushort)((ushort)(dVar6 == dVar5) << 0xe) >> 8)) - 1) < 0x40) {
      uStack_4f57c = (double)local_30;
      iStack_4f580 = param_1[local_30 * 2 + 0x52982];
      iStack_4f584 = param_1[local_30 * 2 + 0x52981];
    }
  }
  dStack_4f58c = (*(double *)(param_1 + 0x654e2) * *(double *)(param_1 + 0x654e4)) /
                 (*(double *)(param_1 + 0x654e6) * *(double *)(param_1 + 0x654e8));
  uStack_6f754 = SUB84(local_4c - local_44,0);
  uStack_6f750 = (uint)((ulonglong)(local_4c - local_44) >> 0x20);
  uStack_4f590 = uStack_6f750 & 0x7fffffff;
  uStack_4f594 = uStack_6f754;
  for (local_30 = 0; local_30 < 0x1000; local_30 = local_30 + 1) {
    *(double *)(param_1 + local_30 * 2 + 0x613e1) =
         *(double *)(param_1 + local_30 * 2 + 0x613e1) / (double)param_1[0x653e1];
    *(double *)(param_1 + local_30 * 2 + 0x633e1) =
         *(double *)(param_1 + local_30 * 2 + 0x633e1) / (double)param_1[0x653e1];
  }
  for (local_30 = 300; local_30 < 0xed4; local_30 = local_30 + 1) {
    *(undefined4 *)(&uStack_576bc + local_30) = 0;
    *(undefined4 *)((int)&uStack_576bc + local_30 * 8 + 4) = 0;
    *(undefined4 *)(&uStack_5f6bc + local_30) = 0;
    *(undefined4 *)((int)&uStack_5f6bc + local_30 * 8 + 4) = 0;
    *(undefined4 *)(adStack_676b4 + local_30 + -1) = 0;
    *(undefined4 *)((int)adStack_676b4 + local_30 * 8 + -4) = 0;
    *(undefined4 *)(&uStack_6f6bc + local_30) = 0;
    *(undefined4 *)((int)&uStack_6f6bc + local_30 * 8 + 4) = 0;
    iStack_6f6f0 = 0;
    iStack_6f6ec = 0;
    for (iStack_4f544 = -0xfa; iStack_4f544 < 0xfa; iStack_4f544 = iStack_4f544 + 1) {
      if ((iStack_4f544 < 0x32) && (-0x33 < iStack_4f544)) {
        if ((iStack_4f544 < 3) && (-3 < iStack_4f544)) {
          adStack_676b4[local_30 + -1] =
               adStack_676b4[local_30 + -1] +
               *(double *)(param_1 + (iStack_4f544 + local_30) * 2 + 0x613e1);
          (&uStack_6f6bc)[local_30] =
               (double)(&uStack_6f6bc)[local_30] +
               *(double *)(param_1 + (iStack_4f544 + local_30) * 2 + 0x633e1);
          iStack_6f6f0 = iStack_6f6f0 + 1;
        }
      }
      else {
        (&uStack_576bc)[local_30] =
             (double)(&uStack_576bc)[local_30] +
             *(double *)(param_1 + (iStack_4f544 + local_30) * 2 + 0x613e1);
        (&uStack_5f6bc)[local_30] =
             (double)(&uStack_5f6bc)[local_30] +
             *(double *)(param_1 + (iStack_4f544 + local_30) * 2 + 0x633e1);
        iStack_6f6ec = iStack_6f6ec + 1;
      }
    }
    (&uStack_576bc)[local_30] = (double)(&uStack_576bc)[local_30] / (double)iStack_6f6ec;
    (&uStack_5f6bc)[local_30] = (double)(&uStack_5f6bc)[local_30] / (double)iStack_6f6ec;
    adStack_676b4[local_30 + -1] = adStack_676b4[local_30 + -1] / (double)iStack_6f6f0;
    (&uStack_6f6bc)[local_30] = (double)(&uStack_6f6bc)[local_30] / (double)iStack_6f6f0;
  }
  dVar5 = -10.0;
  iStack_6f6e8 = -1;
  for (local_30 = 2000; local_30 < 0xed4; local_30 = local_30 + 1) {
    dVar6 = sqrt((double)(&uStack_5f6bc)[local_30] -
                 (double)(&uStack_576bc)[local_30] * (double)(&uStack_576bc)[local_30]);
    dVar6 = (double)(&uStack_576bc)[local_30] + dVar6 * _DAT_0805eb38;
    dVar7 = sqrt((double)(&uStack_6f6bc)[local_30] -
                 adStack_676b4[local_30 + -1] * adStack_676b4[local_30 + -1]);
    dStack_6f714 = adStack_676b4[local_30 + -1] - dVar7 * _DAT_0805eb38;
    if ((byte)(dStack_6f714 < 0.0 | (byte)((ushort)((ushort)NAN(dStack_6f714) << 10) >> 8) |
              (byte)((ushort)((ushort)(dStack_6f714 == 0.0) << 0xe) >> 8)) == 1) {
      dStack_6f714 = 0.0;
    }
    if ((adStack_676b4[local_30 + -1] <= adStack_676b4[local_30 + -2]) ||
       (adStack_676b4[local_30 + -1] <= adStack_676b4[local_30])) {
      uStack_6f6dc = -1.0;
    }
    else {
      uStack_6f6dc = (dStack_6f714 - dVar6) / (dStack_6f714 + dVar6);
    }
    if (local_30 == 2000) {
      uStack_6f6e4 = (undefined4)uStack_6f6dc;
      uStack_6f6e0 = uStack_6f6dc._4_4_;
    }
    dVar6 = -uStack_6f6dc / (double)CONCAT44(uStack_6f6e0,uStack_6f6e4);
    if (dVar5 < dVar6) {
      iStack_6f6e8 = local_30;
      dVar5 = dVar6;
    }
  }
  *(double *)(param_2 + 0x2c) = dVar5;
  *(double *)(param_2 + 0x2e) = _DAT_0805eb48 * ((double)iStack_6f6e8 / _DAT_0805eb40);
  *param_2 = (undefined4)local_44;
  param_2[1] = local_44._4_4_;
  param_2[2] = (undefined4)local_4c;
  param_2[3] = local_4c._4_4_;
  param_2[6] = (undefined4)local_54;
  param_2[7] = local_54._4_4_;
  param_2[8] = (undefined4)local_5c;
  param_2[9] = local_5c._4_4_;
  param_2[4] = uStack_4f594;
  param_2[5] = uStack_4f590;
  uStack_6f754 = SUB84(local_54 - local_5c,0);
  uStack_6f750 = (uint)((ulonglong)(local_54 - local_5c) >> 0x20);
  param_2[10] = uStack_6f754;
  param_2[0xb] = uStack_6f750 & 0x7fffffff;
  param_2[0xc] = (undefined4)uStack_4f57c;
  param_2[0xd] = uStack_4f57c._4_4_;
  iVar1 = param_1[0x654eb];
  param_2[0xe] = param_1[0x654ea];
  param_2[0xf] = iVar1;
  iVar1 = param_1[0x653eb];
  param_2[0x10] = param_1[0x653ea];
  param_2[0x11] = iVar1;
  iVar1 = param_1[0x653ed];
  param_2[0x12] = param_1[0x653ec];
  param_2[0x13] = iVar1;
  iVar1 = param_1[0x653ef];
  param_2[0x14] = param_1[0x653ee];
  param_2[0x15] = iVar1;
  iVar1 = param_1[0x653f1];
  param_2[0x16] = param_1[0x653f0];
  param_2[0x17] = iVar1;
  if (0.0 < *(double *)(param_1 + 0x653ea)) {
    dStack_6f724 = *(double *)(param_1 + 0x653ec) / *(double *)(param_1 + 0x653ea);
  }
  else {
    dStack_6f724 = 0.0;
  }
  *(double *)(param_2 + 0x18) = dStack_6f724;
  if (0.0 < *(double *)(param_1 + 0x653ee)) {
    dStack_6f734 = *(double *)(param_1 + 0x653f0) / *(double *)(param_1 + 0x653ee);
  }
  else {
    dStack_6f734 = 0.0;
  }
  *(double *)(param_2 + 0x1a) = dStack_6f734;
  uStack_4f68c = (undefined4)local_44;
  uStack_4f688 = local_44._4_4_;
  uStack_4f684 = (undefined4)local_4c;
  uStack_4f680 = local_4c._4_4_;
  uStack_4f67c = (undefined4)local_54;
  uStack_4f678 = local_54._4_4_;
  uStack_4f674 = (undefined4)local_5c;
  uStack_4f670 = local_5c._4_4_;
  uStack_4f66c = (undefined4)uStack_4f57c;
  uStack_4f668 = uStack_4f57c._4_4_;
  iStack_4f664 = param_1[0x654ea];
  iStack_4f660 = param_1[0x654eb];
  dStack_4f65c = *(double *)(param_1 + 0x653ec) / *(double *)(param_1 + 0x653ea);
  dStack_4f654 = *(double *)(param_1 + 0x653f0) / *(double *)(param_1 + 0x653ee);
  param_2[0x30] = 0;
  dVar6 = *(double *)(param_1 + 0x654ea);
  if (((byte)(dVar6 < _DAT_0805eb50 |
              (byte)((ushort)((ushort)(NAN(dVar6) || NAN(_DAT_0805eb50)) << 10) >> 8) |
             (byte)((ushort)((ushort)(dVar6 == _DAT_0805eb50) << 0xe) >> 8)) == 1) &&
     (dVar6 = (double)CONCAT44(uStack_4f590,uStack_4f594),
     (byte)(dVar6 < _DAT_0805eb58 |
            (byte)((ushort)((ushort)(NAN(dVar6) || NAN(_DAT_0805eb58)) << 10) >> 8) |
           (byte)((ushort)((ushort)(dVar6 == _DAT_0805eb58) << 0xe) >> 8)) == 1)) {
    param_2[0x2a] = 0;
    param_2[0x2b] = 0;
    iVar1 = param_2[0x30];
    param_2[iVar1 * 2 + 0x22] = 0x66666666;
    param_2[iVar1 * 2 + 0x23] = 0x3fee6666;
    *(double *)(param_1 + 0x654ec) = _DAT_0805eb60 * *(double *)(param_1 + 0x654ec);
    *(double *)(param_1 + 0x654ee) = _DAT_0805eb50 * *(double *)(param_1 + 0x654ee);
    param_2[0x28] = 0;
    param_2[0x29] = 0xbff00000;
  }
  else {
    lVar4 = (longdouble)FUN_0804cb18(&uStack_4f68c,auStack_4f564,auStack_4f56c,0);
    uStack_4f55c = (double)lVar4;
    FUN_0805cb14(uStack_4f55c,&iStack_4f690,&uStack_4f69c,0,&uStack_4f6ac,&uStack_4f6b4,
                 &uStack_4f6bc);
    *(double *)(param_2 + 0x2a) = (double)iStack_4f690;
    iVar1 = param_2[0x30];
    param_2[iVar1 * 2 + 0x22] = uStack_4f69c;
    param_2[iVar1 * 2 + 0x23] = uStack_4f698;
    param_2[0x28] = uStack_4f6bc;
    param_2[0x29] = uStack_4f6b8;
    iVar1 = param_2[0x30];
    param_2[iVar1 * 2 + 0x1c] = (undefined4)uStack_4f55c;
    param_2[iVar1 * 2 + 0x1d] = uStack_4f55c._4_4_;
    param_2[0x30] = param_2[0x30] + 1;
    if (iStack_4f690 == 0) {
      if (0.0 < dVar5) {
        param_2[0x2a] = 0;
        param_2[0x2b] = 0x40000000;
      }
      else {
        *(double *)(param_1 + 0x654ec) =
             *(double *)(param_1 + 0x654ec) * (double)CONCAT44(uStack_4f6a8,uStack_4f6ac);
        *(double *)(param_1 + 0x654ee) =
             *(double *)(param_1 + 0x654ee) * (double)CONCAT44(uStack_4f6b0,uStack_4f6b4);
      }
    }
    else {
      lVar4 = (longdouble)FUN_0804cb18(&uStack_4f68c,auStack_4f564,auStack_4f56c,1);
      uStack_4f55c = (double)lVar4;
      FUN_0805cb14(uStack_4f55c,&iStack_4f690,&uStack_4f69c,1,&uStack_4f6ac,&uStack_4f6b4,
                   &uStack_4f6bc);
      *(double *)(param_2 + 0x2a) = (double)iStack_4f690;
      iVar1 = param_2[0x30];
      param_2[iVar1 * 2 + 0x22] = uStack_4f69c;
      param_2[iVar1 * 2 + 0x23] = uStack_4f698;
      param_2[0x28] = uStack_4f6bc;
      param_2[0x29] = uStack_4f6b8;
      iVar1 = param_2[0x30];
      param_2[iVar1 * 2 + 0x1c] = (undefined4)uStack_4f55c;
      param_2[iVar1 * 2 + 0x1d] = uStack_4f55c._4_4_;
      param_2[0x30] = param_2[0x30] + 1;
      dStack_6f73c = _DAT_0805eb68 - uStack_4f55c;
      if (1.0 < dStack_6f73c) {
        dStack_6f73c = 1.0;
      }
      if ((byte)(dStack_6f73c < 0.0 | (byte)((ushort)((ushort)NAN(dStack_6f73c) << 10) >> 8) |
                (byte)((ushort)((ushort)(dStack_6f73c == 0.0) << 0xe) >> 8)) == 1) {
        dStack_6f744 = 0.0;
      }
      else {
        dStack_6f744 = dStack_6f73c;
      }
      dStack_4f6a4 = dStack_6f744;
      if (iStack_4f690 == 0) {
        if (0.0 < dVar5) {
          param_2[0x2a] = 0;
          param_2[0x2b] = 0x40000000;
        }
        else {
          *(double *)(param_1 + 0x654ec) =
               *(double *)(param_1 + 0x654ec) * (double)CONCAT44(uStack_4f6a8,uStack_4f6ac);
          *(double *)(param_1 + 0x654ee) =
               *(double *)(param_1 + 0x654ee) * (double)CONCAT44(uStack_4f6b0,uStack_4f6b4);
        }
      }
      else if (*param_1 == 0) {
        *(double *)(param_1 + 0x654ec) =
             *(double *)(param_1 + 0x654ec) * (double)CONCAT44(uStack_4f6a8,uStack_4f6ac);
        *(double *)(param_1 + 0x654ee) =
             *(double *)(param_1 + 0x654ee) * (double)CONCAT44(uStack_4f6b0,uStack_4f6b4);
      }
      else {
        lVar4 = (longdouble)FUN_0804cb18(&uStack_4f68c,auStack_4f564,auStack_4f56c,2);
        uStack_4f55c = (double)lVar4;
        FUN_0805cb14(uStack_4f55c,&iStack_4f690,&uStack_4f69c,2,&uStack_4f6ac,&uStack_4f6b4,
                     &uStack_4f6bc);
        *(double *)(param_2 + 0x2a) = (double)iStack_4f690;
        iVar1 = param_2[0x30];
        param_2[iVar1 * 2 + 0x22] = uStack_4f69c;
        param_2[iVar1 * 2 + 0x23] = uStack_4f698;
        param_2[0x28] = uStack_4f6bc;
        param_2[0x29] = uStack_4f6b8;
        iVar1 = param_2[0x30];
        param_2[iVar1 * 2 + 0x1c] = (undefined4)uStack_4f55c;
        param_2[iVar1 * 2 + 0x1d] = uStack_4f55c._4_4_;
        param_2[0x30] = param_2[0x30] + 1;
        if ((byte)(uStack_4f55c < _DAT_0805eb70 |
                   (byte)((ushort)((ushort)(NAN(uStack_4f55c) || NAN(_DAT_0805eb70)) << 10) >> 8) |
                  (byte)((ushort)((ushort)(uStack_4f55c == _DAT_0805eb70) << 0xe) >> 8)) == 1) {
          param_2[0x2a] = 0;
          param_2[0x2b] = 0x3ff00000;
          *(double *)(param_1 + 0x654ec) =
               *(double *)(param_1 + 0x654ec) * (double)CONCAT44(uStack_4f6a8,uStack_4f6ac);
          *(double *)(param_1 + 0x654ee) =
               *(double *)(param_1 + 0x654ee) * (double)CONCAT44(uStack_4f6b0,uStack_4f6b4);
        }
        else {
          param_2[0x2a] = 0;
          param_2[0x2b] = 0x40000000;
          *(double *)(param_1 + 0x654ec) =
               *(double *)(param_1 + 0x654ec) * (double)CONCAT44(uStack_4f6a8,uStack_4f6ac);
          *(double *)(param_1 + 0x654ee) =
               *(double *)(param_1 + 0x654ee) * (double)CONCAT44(uStack_4f6b0,uStack_4f6b4);
        }
      }
    }
  }
  return;
}


/* ==== FUN_0804c3c0 @ 0804c3c0 ==== */

undefined4 FUN_0804c3c0(int param_1,double *param_2)

{
  double dVar1;
  undefined4 uVar2;
  
  *(undefined4 *)param_2 = 0;
  *(undefined4 *)((int)param_2 + 4) = 0;
  if (*(double *)(param_1 + 0x1953b8) + *(double *)(param_1 + 0x1953b8) <
      *(double *)(param_1 + 0x1953b0)) {
    *param_2 = *(double *)(param_1 + 0x1953b0) /
               (*(double *)(param_1 + 0x1953b0) + *(double *)(param_1 + 0x1953b8));
    uVar2 = 0;
  }
  else if (*(double *)(param_1 + 0x1953b0) + *(double *)(param_1 + 0x1953b0) <
           *(double *)(param_1 + 0x1953b8)) {
    *param_2 = *(double *)(param_1 + 0x1953b8) /
               (*(double *)(param_1 + 0x1953b0) + *(double *)(param_1 + 0x1953b8));
    uVar2 = 1;
  }
  else {
    dVar1 = *(double *)(param_1 + 0x1953b0);
    if (((byte)(dVar1 < 0.0 | (byte)((ushort)((ushort)NAN(dVar1) << 10) >> 8) |
               (byte)((ushort)((ushort)(dVar1 == 0.0) << 0xe) >> 8)) == 0x40) &&
       (dVar1 = *(double *)(param_1 + 0x1953b8),
       (byte)(dVar1 < 0.0 | (byte)((ushort)((ushort)NAN(dVar1) << 10) >> 8) |
             (byte)((ushort)((ushort)(dVar1 == 0.0) << 0xe) >> 8)) == 0x40)) {
      *(undefined4 *)param_2 = 0;
      *(undefined4 *)((int)param_2 + 4) = 0;
      uVar2 = 2;
    }
    else {
      *param_2 = *(double *)(param_1 + 0x1953b8) /
                 (*(double *)(param_1 + 0x1953b0) + *(double *)(param_1 + 0x1953b8));
      uVar2 = 2;
    }
  }
  return uVar2;
}


/* ==== FUN_0804c4ec @ 0804c4ec ==== */

void FUN_0804c4ec(undefined4 *param_1,double param_2,double param_3,double param_4,double param_5)

{
  int iVar1;
  double *pdVar2;
  double local_1c;
  double local_14;
  
  local_1c = param_2 + param_4;
  local_14 = param_3 + param_5;
  pdVar2 = &local_1c;
  for (iVar1 = 4; iVar1 != 0; iVar1 = iVar1 + -1) {
    *param_1 = *(undefined4 *)pdVar2;
    pdVar2 = (double *)((int)pdVar2 + 4);
    param_1 = param_1 + 1;
  }
  return;
}


/* ==== FUN_0804c520 @ 0804c520 ==== */

void FUN_0804c520(undefined4 *param_1,double param_2,double param_3,double param_4,double param_5)

{
  int iVar1;
  double *pdVar2;
  double local_1c;
  double local_14;
  
  local_1c = param_2 - param_4;
  local_14 = param_3 - param_5;
  pdVar2 = &local_1c;
  for (iVar1 = 4; iVar1 != 0; iVar1 = iVar1 + -1) {
    *param_1 = *(undefined4 *)pdVar2;
    pdVar2 = (double *)((int)pdVar2 + 4);
    param_1 = param_1 + 1;
  }
  return;
}


/* ==== FUN_0804c554 @ 0804c554 ==== */

void FUN_0804c554(undefined4 *param_1,double param_2,double param_3,double param_4,double param_5)

{
  int iVar1;
  double *pdVar2;
  double local_1c;
  double local_14;
  
  local_1c = param_2 * param_4 - param_3 * param_5;
  local_14 = param_3 * param_4 + param_2 * param_5;
  pdVar2 = &local_1c;
  for (iVar1 = 4; iVar1 != 0; iVar1 = iVar1 + -1) {
    *param_1 = *(undefined4 *)pdVar2;
    pdVar2 = (double *)((int)pdVar2 + 4);
    param_1 = param_1 + 1;
  }
  return;
}


/* ==== FUN_0804c598 @ 0804c598 ==== */

uint * FUN_0804c598(uint *param_1,uint param_2,undefined4 param_3,undefined4 param_4,uint param_5)

{
  int iVar1;
  uint *puVar2;
  uint *puVar3;
  uint local_1c [4];
  
  local_1c[0] = param_2;
  local_1c[1] = param_3;
  local_1c[2] = param_4;
  local_1c[3] = param_5 ^ 0x80000000;
  puVar2 = local_1c;
  puVar3 = param_1;
  for (iVar1 = 4; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  return param_1;
}


/* ==== FUN_0804c5d8 @ 0804c5d8 ==== */

longdouble FUN_0804c5d8(double param_1,double param_2)

{
  double dVar1;
  
  dVar1 = sqrt(param_2 * param_2 + param_1 * param_1);
  return (longdouble)dVar1;
}


/* ==== FUN_0804c600 @ 0804c600 ==== */

longdouble FUN_0804c600(double param_1,double param_2)

{
  return (longdouble)param_2 * (longdouble)param_2 + (longdouble)param_1 * (longdouble)param_1;
}


/* ==== FUN_0804c614 @ 0804c614 ==== */

undefined4 *
FUN_0804c614(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 local_2c [4];
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  local_14 = param_2;
  local_10 = param_3;
  local_1c = param_4;
  local_18 = param_5;
  local_2c[0] = param_2;
  local_2c[1] = param_3;
  local_2c[2] = param_4;
  local_2c[3] = param_5;
  puVar2 = local_2c;
  puVar3 = param_1;
  for (iVar1 = 4; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  return param_1;
}


/* ==== FUN_0804c668 @ 0804c668 ==== */

int FUN_0804c668(short *param_1,int param_2,int param_3,double *param_4,double *param_5)

{
  double *local_10;
  short *local_8;
  
  local_10 = param_4;
  for (local_8 = param_1; local_8 < param_1 + param_2; local_8 = local_8 + param_3) {
    *local_10 = (double)*local_8;
    local_10 = local_10 + 1;
  }
  *param_5 = *param_5 + 1.0;
  return (int)local_10 - (int)param_4 >> 3;
}


/* ==== FUN_0804c6d0 @ 0804c6d0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longdouble FUN_0804c6d0(undefined4 param_1,undefined4 param_2,double *param_3)

{
  double local_1c;
  
  local_1c = ((double)CONCAT44(param_2,param_1) - *param_3) * param_3[1] * param_3[2];
  if ((byte)(local_1c < _DAT_0805eb78 |
             (byte)((ushort)((ushort)(NAN(local_1c) || NAN(_DAT_0805eb78)) << 10) >> 8) |
            (byte)((ushort)((ushort)(local_1c == _DAT_0805eb78) << 0xe) >> 8)) == 1) {
    local_1c = -1.0;
  }
  if (1.0 < local_1c) {
    local_1c = 1.0;
  }
  return (longdouble)local_1c;
}


/* ==== FUN_0804c74c @ 0804c74c ==== */

longdouble FUN_0804c74c(undefined4 param_1,undefined4 param_2,double *param_3)

{
  return (longdouble)(((double)CONCAT44(param_2,param_1) - *param_3) * param_3[1] * param_3[2]);
}


/* ==== FUN_0804c780 @ 0804c780 ==== */

longdouble FUN_0804c780(int param_1,int param_2)

{
  int local_18;
  double local_14;
  
  local_14 = 0.0;
  for (local_18 = 0; local_18 < *(int *)(param_2 + 0xf4); local_18 = local_18 + 1) {
    local_14 = local_14 +
               *(double *)(param_1 + local_18 * 8) * *(double *)(local_18 * 8 + 0x14 + param_2);
  }
  return (longdouble)*(int *)(param_2 + 0x10) * (longdouble)local_14;
}


/* ==== FUN_0804c7e8 @ 0804c7e8 ==== */

void FUN_0804c7e8(int param_1,int param_2,int param_3,undefined4 param_4,int param_5)

{
  int iVar1;
  longdouble lVar2;
  int local_c;
  
  for (local_c = 0; local_c < param_3; local_c = local_c + 1) {
    iVar1 = param_1 + local_c * 0xe8;
    lVar2 = (longdouble)
            FUN_0804c6d0(*(undefined4 *)(param_2 * 8 + iVar1),
                         *(undefined4 *)(param_2 * 8 + 4 + iVar1),param_4);
    *(double *)(param_2 * 8 + param_5 + local_c * 0xe8) = (double)lVar2;
    *(undefined4 *)(param_5 + 0xe4 + local_c * 0xe8) =
         *(undefined4 *)(param_1 + 0xe4 + local_c * 0xe8);
    *(undefined4 *)(param_5 + 0xe0 + local_c * 0xe8) =
         *(undefined4 *)(param_1 + 0xe0 + local_c * 0xe8);
  }
  return;
}


/* ==== FUN_0804c900 @ 0804c900 ==== */

void FUN_0804c900(int param_1,int param_2,int param_3,undefined4 param_4,int param_5)

{
  int iVar1;
  longdouble lVar2;
  int local_c;
  
  for (local_c = 0; local_c < param_3; local_c = local_c + 1) {
    iVar1 = param_1 + local_c * 0xe8;
    lVar2 = (longdouble)
            FUN_0804c74c(*(undefined4 *)(param_2 * 8 + iVar1),
                         *(undefined4 *)(param_2 * 8 + 4 + iVar1),param_4);
    *(double *)(param_2 * 8 + param_5 + local_c * 0xe8) = (double)lVar2;
    *(undefined4 *)(param_5 + 0xe4 + local_c * 0xe8) =
         *(undefined4 *)(param_1 + 0xe4 + local_c * 0xe8);
    *(undefined4 *)(param_5 + 0xe0 + local_c * 0xe8) =
         *(undefined4 *)(param_1 + 0xe0 + local_c * 0xe8);
  }
  return;
}


/* ==== FUN_0804ca18 @ 0804ca18 ==== */

void FUN_0804ca18(int param_1,undefined4 param_2,int param_3,int param_4,int param_5)

{
  longdouble lVar1;
  int local_c;
  
  for (local_c = 0; local_c < param_5; local_c = local_c + 1) {
    lVar1 = (longdouble)FUN_0804c780(local_c * 0xe8 + param_1,param_2);
    *(double *)(param_4 * 8 + param_3 + local_c * 0xe8) = (double)lVar1;
    *(undefined4 *)(param_3 + 0xe0 + local_c * 0xe8) =
         *(undefined4 *)(param_1 + 0xe0 + local_c * 0xe8);
    *(undefined4 *)(param_3 + 0xe4 + local_c * 0xe8) =
         *(undefined4 *)(param_1 + 0xe4 + local_c * 0xe8);
  }
  return;
}


/* ==== FUN_0804cb18 @ 0804cb18 ==== */

longdouble FUN_0804cb18(undefined4 param_1,double *param_2,double *param_3,int param_4)

{
  int local_520;
  undefined4 local_51c;
  undefined4 local_518;
  undefined4 local_514;
  undefined4 uStack_510;
  undefined4 local_50c;
  undefined4 local_508;
  undefined4 local_504;
  undefined4 local_500;
  undefined4 local_4fc;
  undefined4 local_4f8;
  undefined4 local_4f4;
  undefined4 local_4f0;
  undefined4 local_4ec;
  undefined4 local_4e8;
  undefined4 local_4e4;
  undefined4 local_4e0;
  undefined4 local_4dc;
  undefined4 local_4d8;
  undefined4 local_4d4;
  undefined4 local_4d0;
  undefined4 local_4cc;
  undefined4 local_4c8;
  undefined4 local_4c4;
  undefined4 local_4c0;
  undefined4 local_4bc;
  undefined4 local_4b8;
  undefined4 local_4b4;
  undefined4 local_4b0;
  undefined4 local_4ac;
  undefined4 local_4a8;
  undefined4 local_4a4;
  undefined4 local_4a0;
  undefined4 local_49c;
  undefined4 local_498;
  undefined4 local_494;
  undefined4 local_490;
  undefined4 local_48c;
  undefined4 local_488;
  undefined4 local_484;
  undefined4 local_480;
  undefined4 local_47c;
  undefined4 local_478;
  undefined4 local_474;
  undefined4 local_470;
  undefined4 local_46c;
  undefined4 local_428;
  undefined4 *local_410;
  undefined4 local_40c;
  undefined4 local_408;
  undefined4 local_404;
  undefined4 uStack_400;
  undefined4 local_3fc;
  undefined4 local_3f8;
  undefined4 *local_3e8;
  undefined4 *local_3e4;
  undefined4 local_3e0;
  double local_3dc [30];
  undefined1 local_2ec [240];
  undefined1 local_1fc [228];
  undefined4 local_118;
  undefined1 local_10c [252];
  void *local_10;
  
  local_3e0 = 1;
  local_10 = calloc(5000,0xe8);
  local_3e4 = calloc(8,0x18);
  local_3e8 = calloc(0x1c,0x18);
  local_410 = calloc(0x14,0xf8);
  if (param_4 == 1) {
    *local_3e4 = 0x7ae147ae;
    local_3e4[1] = 0x40d21fa4;
    local_3e4[2] = 0x9ee94aee;
    local_3e4[3] = 0x3f251c17;
    local_3e4[4] = 0;
    local_3e4[5] = 0x3ff00000;
    local_3e4[6] = 0x66666666;
    local_3e4[7] = 0x40ccfd86;
    local_3e4[8] = 0x1068e85;
    local_3e4[9] = 0x3f1abf8c;
    local_3e4[10] = 0;
    local_3e4[0xb] = 0x3ff00000;
    local_3e4[0xc] = 0x5c28f5c3;
    local_3e4[0xd] = 0x40d24e0f;
    local_3e4[0xe] = 0x26f5a6fa;
    local_3e4[0xf] = 0x3f2439a2;
    local_3e4[0x10] = 0;
    local_3e4[0x11] = 0x3ff00000;
    local_3e4[0x12] = 0x70a3d70a;
    local_3e4[0x13] = 0x40c8743d;
    local_3e4[0x14] = 0xecaefa32;
    local_3e4[0x15] = 0x3f0d6e7c;
    local_3e4[0x16] = 0;
    local_3e4[0x17] = 0x3ff00000;
    local_3e4[0x18] = 0;
    local_3e4[0x19] = 0x40d0d3e0;
    local_3e4[0x1a] = 0xb6516045;
    local_3e4[0x1b] = 0x3f1b20ed;
    local_3e4[0x1c] = 0;
    local_3e4[0x1d] = 0x3ff00000;
    local_3e4[0x1e] = 0x3ac0c62e;
    local_3e4[0x1f] = 0x3ff31f8e;
    local_3e4[0x20] = 0xc2c6b98d;
    local_3e4[0x21] = 0x3fdaf26b;
    local_3e4[0x22] = 0;
    local_3e4[0x23] = 0x3ff00000;
    local_3e4[0x24] = 0xf3b2eaa3;
    local_3e4[0x25] = 0x3fe1af91;
    local_3e4[0x26] = 0xfdfc19c1;
    local_3e4[0x27] = 0x3ff67662;
    local_3e4[0x28] = 0;
    local_3e4[0x29] = 0x3ff00000;
    local_3e4[0x2a] = 0x99616576;
    local_3e4[0x2b] = 0x3fe256c8;
    local_3e4[0x2c] = 0xfc58ab93;
    local_3e4[0x2d] = 0x3ff370a6;
    local_3e4[0x2e] = 0;
    local_3e4[0x2f] = 0x3ff00000;
    *local_410 = 0xda7b0b39;
    local_410[1] = 0x40259fe1;
    local_410[2] = 0xc84b5dcc;
    local_410[3] = 0x400cdd07;
    local_410[4] = 1;
    local_410[0x3d] = 8;
    local_410[5] = 0;
    local_410[6] = 0x40534000;
    local_410[7] = 0;
    local_410[8] = 0xc0080000;
    local_410[9] = 0;
    local_410[10] = 0xc04f0000;
    local_410[0xb] = 0;
    local_410[0xc] = 0xc0240000;
    local_410[0xd] = 0;
    local_410[0xe] = 0;
    local_410[0xf] = 0;
    local_410[0x10] = 0xc0200000;
    local_410[0x11] = 0;
    local_410[0x12] = 0x40240000;
    local_410[0x13] = 0;
    local_410[0x14] = 0x403f0000;
    local_410[0x3e] = 0xb827fa1a;
    local_410[0x3f] = 0x402d4158;
    local_410[0x40] = 0x14c22ee4;
    local_410[0x41] = 0x400a72e5;
    local_410[0x42] = 1;
    local_410[0x7b] = 8;
    local_410[0x43] = 0;
    local_410[0x44] = 0x4055c000;
    local_410[0x45] = 0;
    local_410[0x46] = 0x3ff00000;
    local_410[0x47] = 0;
    local_410[0x48] = 0xc0518000;
    local_410[0x49] = 0;
    local_410[0x4a] = 0xc0300000;
    local_410[0x4b] = 0;
    local_410[0x4c] = 0xc0180000;
    local_410[0x4d] = 0;
    local_410[0x4e] = 0xc0100000;
    local_410[0x4f] = 0;
    local_410[0x50] = 0x40220000;
    local_410[0x51] = 0;
    local_410[0x52] = 0x40450000;
    local_410[0x7c] = 0x2d773190;
    local_410[0x7d] = 0x40298f21;
    local_410[0x7e] = 0xc6eb0b7c;
    local_410[0x7f] = 0x401033bb;
    local_410[0x80] = 1;
    local_410[0xb9] = 8;
    local_410[0x81] = 0;
    local_410[0x82] = 0x40578000;
    local_410[0x83] = 0;
    local_410[0x84] = 0xbff00000;
    local_410[0x85] = 0;
    local_410[0x86] = 0xc054c000;
    local_410[0x87] = 0;
    local_410[0x88] = 0xc0280000;
    local_410[0x89] = 0;
    local_410[0x8a] = 0x40080000;
    local_410[0x8b] = 0;
    local_410[0x8c] = 0xc0220000;
    local_410[0x8d] = 0;
    local_410[0x8e] = 0x40280000;
    local_410[0x8f] = 0;
    local_410[0x90] = 0x40468000;
    local_410[0xba] = 0x5d0fa59;
    local_410[0xbb] = 0x40323df5;
    local_410[0xbc] = 0x7021d10b;
    local_410[0xbd] = 0x40134024;
    local_410[0xbe] = 1;
    local_410[0xf7] = 8;
    local_410[0xbf] = 0;
    local_410[0xc0] = 0x40538000;
    local_410[0xc1] = 0;
    local_410[0xc2] = 0;
    local_410[0xc3] = 0;
    local_410[0xc4] = 0xc04f0000;
    local_410[0xc5] = 0;
    local_410[0xc6] = 0xc0320000;
    local_410[199] = 0;
    local_410[200] = 0xc0080000;
    local_410[0xc9] = 0;
    local_410[0xca] = 0xc0240000;
    local_410[0xcb] = 0;
    local_410[0xcc] = 0x40260000;
    local_410[0xcd] = 0;
    local_410[0xce] = 0x40448000;
    local_410[0xf8] = 0x34acaff7;
    local_410[0xf9] = 0x402e7529;
    local_410[0xfa] = 0xa0dfdef8;
    local_410[0xfb] = 0x400dfabd;
    local_410[0xfc] = 1;
    local_410[0x135] = 8;
    local_410[0xfd] = 0;
    local_410[0xfe] = 0x40544000;
    local_410[0xff] = 0;
    local_410[0x100] = 0xbff00000;
    local_410[0x101] = 0;
    local_410[0x102] = 0xc0510000;
    local_410[0x103] = 0;
    local_410[0x104] = 0xc02c0000;
    local_410[0x105] = 0;
    local_410[0x106] = 0;
    local_410[0x107] = 0;
    local_410[0x108] = 0xc0200000;
    local_410[0x109] = 0;
    local_410[0x10a] = 0x40280000;
    local_410[0x10b] = 0;
    local_410[0x10c] = 0x40458000;
    local_410[0x136] = 0x5460aa65;
    local_410[0x137] = 0x40303f52;
    local_410[0x138] = 0x4de3b8a2;
    local_410[0x139] = 0x40103b7e;
    local_410[0x13a] = 1;
    local_410[0x173] = 8;
    local_410[0x13b] = 0;
    local_410[0x13c] = 0x4053c000;
    local_410[0x13d] = 0;
    local_410[0x13e] = 0x40080000;
    local_410[0x13f] = 0;
    local_410[0x140] = 0xc050c000;
    local_410[0x141] = 0;
    local_410[0x142] = 0xc0340000;
    local_410[0x143] = 0;
    local_410[0x144] = 0xc0000000;
    local_410[0x145] = 0;
    local_410[0x146] = 0xc0140000;
    local_410[0x147] = 0;
    local_410[0x148] = 0x40260000;
    local_410[0x149] = 0;
    local_410[0x14a] = 0x40490000;
    local_410[0x174] = 0x8216c615;
    local_410[0x175] = 0x402c541c;
    local_410[0x176] = 0x4d8fd5cb;
    local_410[0x177] = 0x4011c3f2;
    local_410[0x178] = 1;
    local_410[0x1b1] = 8;
    local_410[0x179] = 0;
    local_410[0x17a] = 0x40548000;
    local_410[0x17b] = 0;
    local_410[0x17c] = 0;
    local_410[0x17d] = 0;
    local_410[0x17e] = 0xc0504000;
    local_410[0x17f] = 0;
    local_410[0x180] = 0xc0300000;
    local_410[0x181] = 0;
    local_410[0x182] = 0xc0180000;
    local_410[0x183] = 0;
    local_410[0x184] = 0xc0080000;
    local_410[0x185] = 0;
    local_410[0x186] = 0x40260000;
    local_410[0x187] = 0;
    local_410[0x188] = 0x40450000;
    local_410[0x1b2] = 0x20afa2f0;
    local_410[0x1b3] = 0x4028a8cd;
    local_410[0x1b4] = 0x88b1140a;
    local_410[0x1b5] = 0x400fa761;
    local_410[0x1b6] = 1;
    local_410[0x1ef] = 8;
    local_410[0x1b7] = 0;
    local_410[0x1b8] = 0x40534000;
    local_410[0x1b9] = 0;
    local_410[0x1ba] = 0;
    local_410[0x1bb] = 0;
    local_410[0x1bc] = 0xc04f0000;
    local_410[0x1bd] = 0;
    local_410[0x1be] = 0xc0330000;
    local_410[0x1bf] = 0;
    local_410[0x1c0] = 0xc0000000;
    local_410[0x1c1] = 0;
    local_410[0x1c2] = 0xc0200000;
    local_410[0x1c3] = 0;
    local_410[0x1c4] = 0x402a0000;
    local_410[0x1c5] = 0;
    local_410[0x1c6] = 0x40458000;
    local_410[0x1f0] = 0xf91e646f;
    local_410[0x1f1] = 0x402d8183;
    local_410[0x1f2] = 0x60242d06;
    local_410[499] = 0x400f5974;
    local_410[500] = 1;
    local_410[0x22d] = 8;
    local_410[0x1f5] = 0;
    local_410[0x1f6] = 0x4054c000;
    local_410[0x1f7] = 0;
    local_410[0x1f8] = 0x40080000;
    local_410[0x1f9] = 0;
    local_410[0x1fa] = 0xc0504000;
    local_410[0x1fb] = 0;
    local_410[0x1fc] = 0xc0360000;
    local_410[0x1fd] = 0;
    local_410[0x1fe] = 0xc0180000;
    local_410[0x1ff] = 0;
    local_410[0x200] = 0xc0180000;
    local_410[0x201] = 0;
    local_410[0x202] = 0x40280000;
    local_410[0x203] = 0;
    local_410[0x204] = 0x40488000;
    local_410[0x22e] = 0x30014f8b;
    local_410[0x22f] = 0x402c519e;
    local_410[0x230] = 0x9ac36545;
    local_410[0x231] = 0x401152ca;
    local_410[0x232] = 1;
    local_410[0x26b] = 8;
    local_410[0x233] = 0;
    local_410[0x234] = 0x40568000;
    local_410[0x235] = 0;
    local_410[0x236] = 0;
    local_410[0x237] = 0;
    local_410[0x238] = 0xc0520000;
    local_410[0x239] = 0;
    local_410[0x23a] = 0xc0330000;
    local_410[0x23b] = 0;
    local_410[0x23c] = 0xc0000000;
    local_410[0x23d] = 0;
    local_410[0x23e] = 0xc0220000;
    local_410[0x23f] = 0;
    local_410[0x240] = 0x402c0000;
    local_410[0x241] = 0;
    local_410[0x242] = 0x40490000;
    local_410[0x26c] = 0x710cb296;
    local_410[0x26d] = 0x40324bac;
    local_410[0x26e] = 0x1c7de508;
    local_410[0x26f] = 0x4011f1cd;
    local_410[0x270] = 1;
    local_410[0x2a9] = 8;
    local_410[0x271] = 0;
    local_410[0x272] = 0x40524000;
    local_410[0x273] = 0;
    local_410[0x274] = 0x3ff00000;
    local_410[0x275] = 0;
    local_410[0x276] = 0xc04d8000;
    local_410[0x277] = 0;
    local_410[0x278] = 0xc0300000;
    local_410[0x279] = 0;
    local_410[0x27a] = 0;
    local_410[0x27b] = 0;
    local_410[0x27c] = 0xc02a0000;
    local_410[0x27d] = 0;
    local_410[0x27e] = 0x40220000;
    local_410[0x27f] = 0;
    local_410[0x280] = 0x40418000;
    local_410[0x2aa] = 0x2b55ef20;
    local_410[0x2ab] = 0x402fae13;
    local_410[0x2ac] = 0xd71f3626;
    local_410[0x2ad] = 0x400c2a86;
    local_410[0x2ae] = 1;
    local_410[0x2e7] = 8;
    local_410[0x2af] = 0;
    local_410[0x2b0] = 0x40528000;
    local_410[0x2b1] = 0;
    local_410[0x2b2] = 0x40180000;
    local_410[0x2b3] = 0;
    local_410[0x2b4] = 0xc0504000;
    local_410[0x2b5] = 0;
    local_410[0x2b6] = 0xc0330000;
    local_410[0x2b7] = 0;
    local_410[0x2b8] = 0;
    local_410[0x2b9] = 0;
    local_410[0x2ba] = 0xc0140000;
    local_410[699] = 0;
    local_410[700] = 0x40220000;
    local_410[0x2bd] = 0;
    local_410[0x2be] = 0x40478000;
    local_410[0x2e8] = 0x27a63737;
    local_410[0x2e9] = 0x402aa12c;
    local_410[0x2ea] = 0x2de00d2;
    local_410[0x2eb] = 0x40118a09;
    local_410[0x2ec] = 1;
    local_410[0x325] = 8;
    local_410[0x2ed] = 0;
    local_410[0x2ee] = 0x40524000;
    local_410[0x2ef] = 0;
    local_410[0x2f0] = 0x40100000;
    local_410[0x2f1] = 0;
    local_410[0x2f2] = 0xc04e8000;
    local_410[0x2f3] = 0;
    local_410[0x2f4] = 0xc0310000;
    local_410[0x2f5] = 0;
    local_410[0x2f6] = 0xbff00000;
    local_410[0x2f7] = 0;
    local_410[0x2f8] = 0xc0280000;
    local_410[0x2f9] = 0;
    local_410[0x2fa] = 0x40200000;
    local_410[0x2fb] = 0;
    local_410[0x2fc] = 0x40438000;
    local_410[0x326] = 0x58793dd9;
    local_410[0x327] = 0x402dc5a8;
    local_410[0x328] = 0xd816aceb;
    local_410[0x329] = 0x400f0263;
    local_410[0x32a] = 1;
    local_410[0x363] = 8;
    local_410[0x32b] = 0;
    local_410[0x32c] = 0x40568000;
    local_410[0x32d] = 0;
    local_410[0x32e] = 0x40000000;
    local_410[0x32f] = 0;
    local_410[0x330] = 0xc051c000;
    local_410[0x331] = 0;
    local_410[0x332] = 0xc0310000;
    local_410[0x333] = 0;
    local_410[0x334] = 0xc0000000;
    local_410[0x335] = 0;
    local_410[0x336] = 0xc0260000;
    local_410[0x337] = 0;
    local_410[0x338] = 0x40220000;
    local_410[0x339] = 0;
    local_410[0x33a] = 0x40440000;
    local_410[0x364] = 0x70110a13;
    local_410[0x365] = 0x4030cd08;
    local_410[0x366] = 0x1dc93ea3;
    local_410[0x367] = 0x40113136;
    local_410[0x368] = 1;
    local_410[0x3a1] = 8;
    local_410[0x369] = 0;
    local_410[0x36a] = 0x40548000;
    local_410[0x36b] = 0;
    local_410[0x36c] = 0;
    local_410[0x36d] = 0;
    local_410[0x36e] = 0xc0504000;
    local_410[0x36f] = 0;
    local_410[0x370] = 0xc02a0000;
    local_410[0x371] = 0;
    local_410[0x372] = 0xc0140000;
    local_410[0x373] = 0;
    local_410[0x374] = 0xc0200000;
    local_410[0x375] = 0;
    local_410[0x376] = 0x40220000;
    local_410[0x377] = 0;
    local_410[0x378] = 0x40408000;
    local_410[0x3a2] = 0x1ef73c0c;
    local_410[0x3a3] = 0x4029d92e;
    local_410[0x3a4] = 0x2b734b51;
    local_410[0x3a5] = 0x400fb584;
    local_410[0x3a6] = 1;
    local_410[0x3df] = 8;
    local_410[0x3a7] = 0;
    local_410[0x3a8] = 0x40554000;
    local_410[0x3a9] = 0;
    local_410[0x3aa] = 0x40000000;
    local_410[0x3ab] = 0;
    local_410[0x3ac] = 0xc0514000;
    local_410[0x3ad] = 0;
    local_410[0x3ae] = 0xc02c0000;
    local_410[0x3af] = 0;
    local_410[0x3b0] = 0xc0080000;
    local_410[0x3b1] = 0;
    local_410[0x3b2] = 0xc0240000;
    local_410[0x3b3] = 0;
    local_410[0x3b4] = 0x401c0000;
    local_410[0x3b5] = 0;
    local_410[0x3b6] = 0x40420000;
    local_410[0x3e0] = 0xb1af3a15;
    local_410[0x3e1] = 0x402d344b;
    local_410[0x3e2] = 0x6c15d2d0;
    local_410[0x3e3] = 0x4010be23;
    local_410[0x3e4] = 1;
    local_410[0x41d] = 8;
    local_410[0x3e5] = 0;
    local_410[0x3e6] = 0x4058c000;
    local_410[999] = 0;
    local_410[1000] = 0;
    local_410[0x3e9] = 0;
    local_410[0x3ea] = 0xc053c000;
    local_410[0x3eb] = 0;
    local_410[0x3ec] = 0xc0330000;
    local_410[0x3ed] = 0;
    local_410[0x3ee] = 0xbff00000;
    local_410[0x3ef] = 0;
    local_410[0x3f0] = 0xc0260000;
    local_410[0x3f1] = 0;
    local_410[0x3f2] = 0x402c0000;
    local_410[0x3f3] = 0;
    local_410[0x3f4] = 0x40480000;
    local_410[0x41e] = 0xa6612839;
    local_410[0x41f] = 0x403397ed;
    local_410[0x420] = 0x49235f81;
    local_410[0x421] = 0x4012fe10;
    local_410[0x422] = 1;
    local_410[0x45b] = 8;
    local_410[0x423] = 0;
    local_410[0x424] = 0x40554000;
    local_410[0x425] = 0;
    local_410[0x426] = 0xbff00000;
    local_410[0x427] = 0;
    local_410[0x428] = 0xc0500000;
    local_410[0x429] = 0;
    local_410[0x42a] = 0xc02e0000;
    local_410[0x42b] = 0;
    local_410[0x42c] = 0xc0180000;
    local_410[0x42d] = 0;
    local_410[0x42e] = 0xc0080000;
    local_410[0x42f] = 0;
    local_410[0x430] = 0x40240000;
    local_410[0x431] = 0;
    local_410[0x432] = 0x40418000;
    local_410[0x45c] = 0xf52fc265;
    local_410[0x45d] = 0x402806f3;
    local_410[0x45e] = 0x11904b4;
    local_410[0x45f] = 0x400c8e15;
    local_410[0x460] = 1;
    local_410[0x499] = 8;
    local_410[0x461] = 0;
    local_410[0x462] = 0x40584000;
    local_410[0x463] = 0;
    local_410[0x464] = 0xbff00000;
    local_410[0x465] = 0;
    local_410[0x466] = 0xc0534000;
    local_410[0x467] = 0;
    local_410[0x468] = 0xc02c0000;
    local_410[0x469] = 0;
    local_410[0x46a] = 0;
    local_410[0x46b] = 0;
    local_410[0x46c] = 0xc0200000;
    local_410[0x46d] = 0;
    local_410[0x46e] = 0x40260000;
    local_410[0x46f] = 0;
    local_410[0x470] = 0x40418000;
    local_410[0x49a] = 0xa68b19a4;
    local_410[0x49b] = 0x40304bb3;
    local_410[0x49c] = 0x3a647fdc;
    local_410[0x49d] = 0x40113a74;
    local_410[0x49e] = 1;
    local_410[0x4d7] = 8;
    local_410[0x49f] = 0;
    local_410[0x4a0] = 0x40574000;
    local_410[0x4a1] = 0;
    local_410[0x4a2] = 0x3ff00000;
    local_410[0x4a3] = 0;
    local_410[0x4a4] = 0xc0540000;
    local_410[0x4a5] = 0;
    local_410[0x4a6] = 0xc0300000;
    local_410[0x4a7] = 0;
    local_410[0x4a8] = 0xc0000000;
    local_410[0x4a9] = 0;
    local_410[0x4aa] = 0xc02a0000;
    local_410[0x4ab] = 0;
    local_410[0x4ac] = 0x40240000;
    local_410[0x4ad] = 0;
    local_410[0x4ae] = 0x40488000;
    *local_3e8 = 0xda7b0b39;
    local_3e8[1] = 0x40259fe1;
    local_3e8[2] = 0xe407d1db;
    local_3e8[3] = 0x3f917175;
    local_3e8[4] = 0;
    local_3e8[5] = 0x3ff00000;
    local_3e8[6] = 0xb827fa1a;
    local_3e8[7] = 0x402d4158;
    local_3e8[8] = 0x43947f53;
    local_3e8[9] = 0x3f8dc151;
    local_3e8[10] = 0;
    local_3e8[0xb] = 0x3ff00000;
    local_3e8[0xc] = 0x2d773190;
    local_3e8[0xd] = 0x40298f21;
    local_3e8[0xe] = 0xb36470ee;
    local_3e8[0xf] = 0x3f89805d;
    local_3e8[0x10] = 0;
    local_3e8[0x11] = 0x3ff00000;
    local_3e8[0x12] = 0x5d0fa59;
    local_3e8[0x13] = 0x40323df5;
    local_3e8[0x14] = 0x48c81ae1;
    local_3e8[0x15] = 0x3f8eb430;
    local_3e8[0x16] = 0;
    local_3e8[0x17] = 0x3ff00000;
    local_3e8[0x18] = 0x34acaff7;
    local_3e8[0x19] = 0x402e7529;
    local_3e8[0x1a] = 0xa6b3329d;
    local_3e8[0x1b] = 0x3f8d62e4;
    local_3e8[0x1c] = 0;
    local_3e8[0x1d] = 0x3ff00000;
    local_3e8[0x1e] = 0x5460aa65;
    local_3e8[0x1f] = 0x40303f52;
    local_3e8[0x20] = 0xfa897387;
    local_3e8[0x21] = 0x3f8c128f;
    local_3e8[0x22] = 0;
    local_3e8[0x23] = 0x3ff00000;
    local_3e8[0x24] = 0x8216c615;
    local_3e8[0x25] = 0x402c541c;
    local_3e8[0x26] = 0xbe6de45f;
    local_3e8[0x27] = 0x3f8f0774;
    local_3e8[0x28] = 0;
    local_3e8[0x29] = 0x3ff00000;
    local_3e8[0x2a] = 0x20afa2f0;
    local_3e8[0x2b] = 0x4028a8cd;
    local_3e8[0x2c] = 0x2c8cd0de;
    local_3e8[0x2d] = 0x3f8e3936;
    local_3e8[0x2e] = 0;
    local_3e8[0x2f] = 0x3ff00000;
    local_3e8[0x30] = 0xf91e646f;
    local_3e8[0x31] = 0x402d8183;
    local_3e8[0x32] = 0x1219322b;
    local_3e8[0x33] = 0x3f8bd820;
    local_3e8[0x34] = 0;
    local_3e8[0x35] = 0x3ff00000;
    local_3e8[0x36] = 0x30014f8b;
    local_3e8[0x37] = 0x402c519e;
    local_3e8[0x38] = 0x9597009;
    local_3e8[0x39] = 0x3f8aa506;
    local_3e8[0x3a] = 0;
    local_3e8[0x3b] = 0x3ff00000;
    local_3e8[0x3c] = 0x710cb296;
    local_3e8[0x3d] = 0x40324bac;
    local_3e8[0x3e] = 0x135cd416;
    local_3e8[0x3f] = 0x3f906177;
    local_3e8[0x40] = 0;
    local_3e8[0x41] = 0x3ff00000;
    local_3e8[0x42] = 0x2b55ef20;
    local_3e8[0x43] = 0x402fae13;
    local_3e8[0x44] = 0x4467b8f7;
    local_3e8[0x45] = 0x3f8d4506;
    local_3e8[0x46] = 0;
    local_3e8[0x47] = 0x3ff00000;
    local_3e8[0x48] = 0x27a63737;
    local_3e8[0x49] = 0x402aa12c;
    local_3e8[0x4a] = 0x606d5315;
    local_3e8[0x4b] = 0x3f8f6940;
    local_3e8[0x4c] = 0;
    local_3e8[0x4d] = 0x3ff00000;
    local_3e8[0x4e] = 0x58793dd9;
    local_3e8[0x4f] = 0x402dc5a8;
    local_3e8[0x50] = 0x88f5319b;
    local_3e8[0x51] = 0x3f8d1f0b;
    local_3e8[0x52] = 0;
    local_3e8[0x53] = 0x3ff00000;
    local_3e8[0x54] = 0x70110a13;
    local_3e8[0x55] = 0x4030cd08;
    local_3e8[0x56] = 0x65fb318f;
    local_3e8[0x57] = 0x3f90aac5;
    local_3e8[0x58] = 0;
    local_3e8[0x59] = 0x3ff00000;
    local_3e8[0x5a] = 0x1ef73c0c;
    local_3e8[0x5b] = 0x4029d92e;
    local_3e8[0x5c] = 0x250bfe10;
    local_3e8[0x5d] = 0x3f8f1b0f;
    local_3e8[0x5e] = 0;
    local_3e8[0x5f] = 0x3ff00000;
    local_3e8[0x60] = 0xb1af3a15;
    local_3e8[0x61] = 0x402d344b;
    local_3e8[0x62] = 0xe4abe6a3;
    local_3e8[99] = 0x3f897763;
    local_3e8[100] = 0;
    local_3e8[0x65] = 0x3ff00000;
    local_3e8[0x66] = 0xa6612839;
    local_3e8[0x67] = 0x403397ed;
    local_3e8[0x68] = 0x1f5a0d68;
    local_3e8[0x69] = 0x3f90b741;
    local_3e8[0x6a] = 0;
    local_3e8[0x6b] = 0x3ff00000;
    local_3e8[0x6c] = 0xf52fc265;
    local_3e8[0x6d] = 0x402806f3;
    local_3e8[0x6e] = 0xefa00b79;
    local_3e8[0x6f] = 0x3f8d00d9;
    local_3e8[0x70] = 0;
    local_3e8[0x71] = 0x3ff00000;
    local_3e8[0x72] = 0xa68b19a4;
    local_3e8[0x73] = 0x40304bb3;
    local_3e8[0x74] = 0xc236c6bc;
    local_3e8[0x75] = 0x3f894d05;
    local_3e8[0x76] = 0;
    local_3e8[0x77] = 0x3ff00000;
    local_51c = 0x10d7be98;
    local_518 = 0xbff2d71c;
    local_514 = 0xf7878b7a;
    uStack_510 = 0x4016981c;
    local_50c = 1;
    local_504 = 0x40300000;
    local_4fc = 0xc0350000;
    local_4f4 = 0xc0000000;
    local_4ec = 0x40360000;
    local_4e4 = 0x40428000;
    local_4dc = 0x40390000;
    local_4d4 = 0x40310000;
    local_4cc = 0x40340000;
    local_4c4 = 0x40340000;
    local_4bc = 0xc03a0000;
    local_4b4 = 0x402a0000;
    local_4ac = 0xc0350000;
    local_4a4 = 0xc0280000;
    local_49c = 0x40200000;
    local_494 = 0x40390000;
    local_48c = 0x40350000;
    local_484 = 0xc0140000;
    local_47c = 0xc0260000;
    local_474 = 0x40000000;
    local_46c = 0xc0370000;
    local_40c = 0x10d7be98;
    local_408 = 0xbff2d71c;
    local_404 = 0x932637f8;
    uStack_400 = 0x3f93d86c;
  }
  else {
    if (param_4 < 2) {
      if (param_4 == 0) {
        *local_3e4 = 0x28f5c28f;
        local_3e4[1] = 0x40d1bfec;
        local_3e4[2] = 0x65b4e5a5;
        local_3e4[3] = 0x3f22cac8;
        local_3e4[4] = 0;
        local_3e4[5] = 0x3ff00000;
        local_3e4[6] = 0xa3d70a4;
        local_3e4[7] = 0x40cd5d77;
        local_3e4[8] = 0x3c35bf6d;
        local_3e4[9] = 0x3f19bd83;
        local_3e4[10] = 0;
        local_3e4[0xb] = 0x3ff00000;
        local_3e4[0xc] = 0xa3d70a4;
        local_3e4[0xd] = 0x40d208e7;
        local_3e4[0xe] = 0xf99bf920;
        local_3e4[0xf] = 0x3f22a262;
        local_3e4[0x10] = 0;
        local_3e4[0x11] = 0x3ff00000;
        local_3e4[0x12] = 0x851eb852;
        local_3e4[0x13] = 0x40c8d2eb;
        local_3e4[0x14] = 0xe06fc809;
        local_3e4[0x15] = 0x3f0e1227;
        local_3e4[0x16] = 0;
        local_3e4[0x17] = 0x3ff00000;
        local_3e4[0x18] = 0;
        local_3e4[0x19] = 0x40d0d3e0;
        local_3e4[0x1a] = 0xb6516045;
        local_3e4[0x1b] = 0x3f1b20ed;
        local_3e4[0x1c] = 0;
        local_3e4[0x1d] = 0x3ff00000;
        local_3e4[0x1e] = 0x2f5dbb9d;
        local_3e4[0x1f] = 0x3ff3114d;
        local_3e4[0x20] = 0x8235cfc6;
        local_3e4[0x21] = 0x3fdade43;
        local_3e4[0x22] = 0;
        local_3e4[0x23] = 0x3ff00000;
        local_3e4[0x24] = 0xe5ba039c;
        local_3e4[0x25] = 0x3fe2dbd9;
        local_3e4[0x26] = 0x195464dc;
        local_3e4[0x27] = 0x3ff45dc6;
        local_3e4[0x28] = 0;
        local_3e4[0x29] = 0x3ff00000;
        local_3e4[0x2a] = 0xfc074cfb;
        local_3e4[0x2b] = 0x3fe1f52b;
        local_3e4[0x2c] = 0xd87b56b8;
        local_3e4[0x2d] = 0x3ff4050b;
        local_3e4[0x2e] = 0;
        local_3e4[0x2f] = 0x3ff00000;
        *local_410 = 0x75b81301;
        local_410[1] = 0x403b8f37;
        local_410[2] = 0x6d4801f7;
        local_410[3] = 0x4035e4e2;
        local_410[4] = 1;
        local_410[0x3d] = 8;
        local_410[5] = 0;
        local_410[6] = 0xc0080000;
        local_410[7] = 0;
        local_410[8] = 0x40380000;
        local_410[9] = 0;
        local_410[10] = 0xc0410000;
        local_410[0xb] = 0;
        local_410[0xc] = 0x40460000;
        local_410[0xd] = 0;
        local_410[0xe] = 0xbff00000;
        local_410[0xf] = 0;
        local_410[0x10] = 0xc0520000;
        local_410[0x11] = 0;
        local_410[0x12] = 0xc01c0000;
        local_410[0x13] = 0;
        local_410[0x14] = 0x40340000;
        local_410[0x3e] = 0xba732df5;
        local_410[0x3f] = 0x403c4e2c;
        local_410[0x40] = 0x92f6e829;
        local_410[0x41] = 0x403550c6;
        local_410[0x42] = 1;
        local_410[0x7b] = 8;
        local_410[0x43] = 0;
        local_410[0x44] = 0xc02c0000;
        local_410[0x45] = 0;
        local_410[0x46] = 0x40408000;
        local_410[0x47] = 0;
        local_410[0x48] = 0xc03c0000;
        local_410[0x49] = 0;
        local_410[0x4a] = 0x40420000;
        local_410[0x4b] = 0;
        local_410[0x4c] = 0;
        local_410[0x4d] = 0;
        local_410[0x4e] = 0xc0524000;
        local_410[0x4f] = 0;
        local_410[0x50] = 0xc01c0000;
        local_410[0x51] = 0;
        local_410[0x52] = 0x403a0000;
        local_410[0x7c] = 0x3b8e4b88;
        local_410[0x7d] = 0x403baba5;
        local_410[0x7e] = 0x1a75cd0c;
        local_410[0x7f] = 0x4035c969;
        local_410[0x80] = 1;
        local_410[0xb9] = 8;
        local_410[0x81] = 0;
        local_410[0x82] = 0xc01c0000;
        local_410[0x83] = 0;
        local_410[0x84] = 0x40420000;
        local_410[0x85] = 0;
        local_410[0x86] = 0xc0410000;
        local_410[0x87] = 0;
        local_410[0x88] = 0x40408000;
        local_410[0x89] = 0;
        local_410[0x8a] = 0;
        local_410[0x8b] = 0;
        local_410[0x8c] = 0xc0520000;
        local_410[0x8d] = 0;
        local_410[0x8e] = 0xc0140000;
        local_410[0x8f] = 0;
        local_410[0x90] = 0x403d0000;
        local_410[0xba] = 0x78811b1e;
        local_410[0xbb] = 0x403c975d;
        local_410[0xbc] = 0xe1da7b0b;
        local_410[0xbd] = 0x4035f1af;
        local_410[0xbe] = 1;
        local_410[0xf7] = 8;
        local_410[0xbf] = 0;
        local_410[0xc0] = 0xc0140000;
        local_410[0xc1] = 0;
        local_410[0xc2] = 0x40440000;
        local_410[0xc3] = 0;
        local_410[0xc4] = 0xc0438000;
        local_410[0xc5] = 0;
        local_410[0xc6] = 0x40420000;
        local_410[199] = 0;
        local_410[200] = 0xc0000000;
        local_410[0xc9] = 0;
        local_410[0xca] = 0xc0530000;
        local_410[0xcb] = 0;
        local_410[0xcc] = 0xc0200000;
        local_410[0xcd] = 0;
        local_410[0xce] = 0x403f0000;
        local_410[0xf8] = 0xf1fddebe;
        local_410[0xf9] = 0x403ddd5e;
        local_410[0xfa] = 0x17d6b65b;
        local_410[0xfb] = 0x40374d09;
        local_410[0xfc] = 1;
        local_410[0x135] = 8;
        local_410[0xfd] = 0;
        local_410[0xfe] = 0xc02a0000;
        local_410[0xff] = 0;
        local_410[0x100] = 0x40448000;
        local_410[0x101] = 0;
        local_410[0x102] = 0xc03f0000;
        local_410[0x103] = 0;
        local_410[0x104] = 0x40408000;
        local_410[0x105] = 0;
        local_410[0x106] = 0xc0000000;
        local_410[0x107] = 0;
        local_410[0x108] = 0xc0524000;
        local_410[0x109] = 0;
        local_410[0x10a] = 0xc0220000;
        local_410[0x10b] = 0;
        local_410[0x10c] = 0x403d0000;
        local_410[0x136] = 0x8d8ec95c;
        local_410[0x137] = 0x403b4440;
        local_410[0x138] = 0xb256ffc1;
        local_410[0x139] = 0x40367b63;
        local_410[0x13a] = 1;
        local_410[0x173] = 8;
        local_410[0x13b] = 0;
        local_410[0x13c] = 0xc0220000;
        local_410[0x13d] = 0;
        local_410[0x13e] = 0x40410000;
        local_410[0x13f] = 0;
        local_410[0x140] = 0xc03f0000;
        local_410[0x141] = 0;
        local_410[0x142] = 0x403e0000;
        local_410[0x143] = 0;
        local_410[0x144] = 0x3ff00000;
        local_410[0x145] = 0;
        local_410[0x146] = 0xc0510000;
        local_410[0x147] = 0;
        local_410[0x148] = 0xc0100000;
        local_410[0x149] = 0;
        local_410[0x14a] = 0x403e0000;
        local_410[0x174] = 0x84230fd0;
        local_410[0x175] = 0x403b7347;
        local_410[0x176] = 0xd42c3c9f;
        local_410[0x177] = 0x40348e9a;
        local_410[0x178] = 1;
        local_410[0x1b1] = 8;
        local_410[0x179] = 0;
        local_410[0x17a] = 0xc0260000;
        local_410[0x17b] = 0;
        local_410[0x17c] = 0x40400000;
        local_410[0x17d] = 0;
        local_410[0x17e] = 0xc0418000;
        local_410[0x17f] = 0;
        local_410[0x180] = 0x40460000;
        local_410[0x181] = 0;
        local_410[0x182] = 0x40000000;
        local_410[0x183] = 0;
        local_410[0x184] = 0xc053c000;
        local_410[0x185] = 0;
        local_410[0x186] = 0xc0080000;
        local_410[0x187] = 0;
        local_410[0x188] = 0x403b0000;
        local_410[0x1b2] = 0xdd1a21ea;
        local_410[0x1b3] = 0x40400041;
        local_410[0x1b4] = 0x1d7dbf48;
        local_410[0x1b5] = 0x40380f38;
        local_410[0x1b6] = 1;
        local_410[0x1ef] = 8;
        local_410[0x1b7] = 0;
        local_410[0x1b8] = 0xc0180000;
        local_410[0x1b9] = 0;
        local_410[0x1ba] = 0x403f0000;
        local_410[0x1bb] = 0;
        local_410[0x1bc] = 0xc03f0000;
        local_410[0x1bd] = 0;
        local_410[0x1be] = 0x40428000;
        local_410[0x1bf] = 0;
        local_410[0x1c0] = 0xc0100000;
        local_410[0x1c1] = 0;
        local_410[0x1c2] = 0xc0510000;
        local_410[0x1c3] = 0;
        local_410[0x1c4] = 0xc0140000;
        local_410[0x1c5] = 0;
        local_410[0x1c6] = 0x403b0000;
        local_410[0x1f0] = 0xdd1a21ea;
        local_410[0x1f1] = 0x403b3441;
        local_410[0x1f2] = 0xd0678c0;
        local_410[499] = 0x40353bfd;
        local_410[500] = 1;
        local_410[0x22d] = 8;
        local_410[0x1f5] = 0;
        local_410[0x1f6] = 0xc0240000;
        local_410[0x1f7] = 0;
        local_410[0x1f8] = 0x403f0000;
        local_410[0x1f9] = 0;
        local_410[0x1fa] = 0xc03c0000;
        local_410[0x1fb] = 0;
        local_410[0x1fc] = 0x40428000;
        local_410[0x1fd] = 0;
        local_410[0x1fe] = 0xc0080000;
        local_410[0x1ff] = 0;
        local_410[0x200] = 0xc051c000;
        local_410[0x201] = 0;
        local_410[0x202] = 0xc01c0000;
        local_410[0x203] = 0;
        local_410[0x204] = 0x40390000;
        local_410[0x22e] = 0xc7e28241;
        local_410[0x22f] = 0x403b1398;
        local_410[0x230] = 0xbd273d5c;
        local_410[0x231] = 0x40356c6f;
        local_410[0x232] = 1;
        local_410[0x26b] = 8;
        local_410[0x233] = 0;
        local_410[0x234] = 0xc0280000;
        local_410[0x235] = 0;
        local_410[0x236] = 0x40420000;
        local_410[0x237] = 0;
        local_410[0x238] = 0xc03c0000;
        local_410[0x239] = 0;
        local_410[0x23a] = 0x40408000;
        local_410[0x23b] = 0;
        local_410[0x23c] = 0xc0080000;
        local_410[0x23d] = 0;
        local_410[0x23e] = 0xc051c000;
        local_410[0x23f] = 0;
        local_410[0x240] = 0xc0140000;
        local_410[0x241] = 0;
        local_410[0x242] = 0x403e0000;
        local_410[0x26c] = 0x9c38b04b;
        local_410[0x26d] = 0x403bb5f9;
        local_410[0x26e] = 0x244a6224;
        local_410[0x26f] = 0x4035dbd1;
        local_410[0x270] = 1;
        local_410[0x2a9] = 8;
        local_410[0x271] = 0;
        local_410[0x272] = 0xc01c0000;
        local_410[0x273] = 0;
        local_410[0x274] = 0x403f0000;
        local_410[0x275] = 0;
        local_410[0x276] = 0xc0408000;
        local_410[0x277] = 0;
        local_410[0x278] = 0x40430000;
        local_410[0x279] = 0;
        local_410[0x27a] = 0;
        local_410[0x27b] = 0;
        local_410[0x27c] = 0xc0524000;
        local_410[0x27d] = 0;
        local_410[0x27e] = 0xc0080000;
        local_410[0x27f] = 0;
        local_410[0x280] = 0x403a0000;
        local_410[0x2aa] = 0x746887a9;
        local_410[0x2ab] = 0x403d5107;
        local_410[0x2ac] = 0x877ee4e2;
        local_410[0x2ad] = 0x403648a2;
        local_410[0x2ae] = 1;
        local_410[0x2e7] = 8;
        local_410[0x2af] = 0;
        local_410[0x2b0] = 0xc0100000;
        local_410[0x2b1] = 0;
        local_410[0x2b2] = 0x40418000;
        local_410[0x2b3] = 0;
        local_410[0x2b4] = 0xc0440000;
        local_410[0x2b5] = 0;
        local_410[0x2b6] = 0x40410000;
        local_410[0x2b7] = 0;
        local_410[0x2b8] = 0x40100000;
        local_410[0x2b9] = 0;
        local_410[0x2ba] = 0xc051c000;
        local_410[699] = 0;
        local_410[700] = 0xc01c0000;
        local_410[0x2bd] = 0;
        local_410[0x2be] = 0x403d0000;
        local_410[0x2e8] = 0x352a8438;
        local_410[0x2e9] = 0x403cf07b;
        local_410[0x2ea] = 0xaa64c2f8;
        local_410[0x2eb] = 0x40351460;
        local_410[0x2ec] = 1;
        local_410[0x325] = 8;
        local_410[0x2ed] = 0;
        local_410[0x2ee] = 0xc0180000;
        local_410[0x2ef] = 0;
        local_410[0x2f0] = 0x403f0000;
        local_410[0x2f1] = 0;
        local_410[0x2f2] = 0xc0438000;
        local_410[0x2f3] = 0;
        local_410[0x2f4] = 0x40460000;
        local_410[0x2f5] = 0;
        local_410[0x2f6] = 0x40080000;
        local_410[0x2f7] = 0;
        local_410[0x2f8] = 0xc053c000;
        local_410[0x2f9] = 0;
        local_410[0x2fa] = 0xbff00000;
        local_410[0x2fb] = 0;
        local_410[0x2fc] = 0x403b0000;
        local_410[0x326] = 0xe410b631;
        local_410[0x327] = 0x404080a0;
        local_410[0x328] = 0xad03d9b;
        local_410[0x329] = 0x4038210c;
        local_410[0x32a] = 1;
        local_410[0x363] = 8;
        local_410[0x32b] = 0;
        local_410[0x32c] = 0xc01c0000;
        local_410[0x32d] = 0;
        local_410[0x32e] = 0x40410000;
        local_410[0x32f] = 0;
        local_410[0x330] = 0xc0408000;
        local_410[0x331] = 0;
        local_410[0x332] = 0x40468000;
        local_410[0x333] = 0;
        local_410[0x334] = 0xc01c0000;
        local_410[0x335] = 0;
        local_410[0x336] = 0xc0534000;
        local_410[0x337] = 0;
        local_410[0x338] = 0xc0140000;
        local_410[0x339] = 0;
        local_410[0x33a] = 0x403c0000;
        local_410[0x364] = 0x3aa79bbb;
        local_410[0x365] = 0x403e46e4;
        local_410[0x366] = 0x7967caea;
        local_410[0x367] = 0x4038ac1e;
        local_410[0x368] = 1;
        local_410[0x3a1] = 8;
        local_410[0x369] = 0;
        local_410[0x36a] = 0xc0140000;
        local_410[0x36b] = 0;
        local_410[0x36c] = 0x40408000;
        local_410[0x36d] = 0;
        local_410[0x36e] = 0xc0430000;
        local_410[0x36f] = 0;
        local_410[0x370] = 0x40440000;
        local_410[0x371] = 0;
        local_410[0x372] = 0;
        local_410[0x373] = 0;
        local_410[0x374] = 0xc0518000;
        local_410[0x375] = 0;
        local_410[0x376] = 0xc0220000;
        local_410[0x377] = 0;
        local_410[0x378] = 0x40350000;
        local_410[0x3a2] = 0x1da7b0b4;
        local_410[0x3a3] = 0x403adafe;
        local_410[0x3a4] = 0x930be0df;
        local_410[0x3a5] = 0x403592a9;
        local_410[0x3a6] = 1;
        local_410[0x3df] = 8;
        local_410[0x3a7] = 0;
        local_410[0x3a8] = 0xc0280000;
        local_410[0x3a9] = 0;
        local_410[0x3aa] = 0x40428000;
        local_410[0x3ab] = 0;
        local_410[0x3ac] = 0xc0408000;
        local_410[0x3ad] = 0;
        local_410[0x3ae] = 0x40438000;
        local_410[0x3af] = 0;
        local_410[0x3b0] = 0xbff00000;
        local_410[0x3b1] = 0;
        local_410[0x3b2] = 0xc053c000;
        local_410[0x3b3] = 0;
        local_410[0x3b4] = 0xc0220000;
        local_410[0x3b5] = 0;
        local_410[0x3b6] = 0x403b0000;
        local_410[0x3e0] = 0x3d31b9b6;
        local_410[0x3e1] = 0x403d9161;
        local_410[0x3e2] = 0x83cf2cf9;
        local_410[0x3e3] = 0x4037c3bb;
        local_410[0x3e4] = 1;
        local_410[0x41d] = 8;
        local_410[0x3e5] = 0;
        local_410[0x3e6] = 0xc01c0000;
        local_410[999] = 0;
        local_410[1000] = 0x403c0000;
        local_410[0x3e9] = 0;
        local_410[0x3ea] = 0xc0428000;
        local_410[0x3eb] = 0;
        local_410[0x3ec] = 0x40440000;
        local_410[0x3ed] = 0;
        local_410[0x3ee] = 0x40140000;
        local_410[0x3ef] = 0;
        local_410[0x3f0] = 0xc053c000;
        local_410[0x3f1] = 0;
        local_410[0x3f2] = 0xc01c0000;
        local_410[0x3f3] = 0;
        local_410[0x3f4] = 0x403a0000;
        local_410[0x41e] = 0x5475a31a;
        local_410[0x41f] = 0x403ee135;
        local_410[0x420] = 0x3f52fc26;
        local_410[0x421] = 0x40369a6f;
        local_410[0x422] = 1;
        local_410[0x45b] = 8;
        local_410[0x423] = 0;
        local_410[0x424] = 0xc0220000;
        local_410[0x425] = 0;
        local_410[0x426] = 0x403a0000;
        local_410[0x427] = 0;
        local_410[0x428] = 0xc0408000;
        local_410[0x429] = 0;
        local_410[0x42a] = 0x404a0000;
        local_410[0x42b] = 0;
        local_410[0x42c] = 0xc0100000;
        local_410[0x42d] = 0;
        local_410[0x42e] = 0xc0554000;
        local_410[0x42f] = 0;
        local_410[0x430] = 0xc01c0000;
        local_410[0x431] = 0;
        local_410[0x432] = 0x40390000;
        local_410[0x45c] = 0xa771c971;
        local_410[0x45d] = 0x40407474;
        local_410[0x45e] = 0xbc408d8f;
        local_410[0x45f] = 0x403957ae;
        local_410[0x460] = 1;
        local_410[0x499] = 8;
        local_410[0x461] = 0;
        local_410[0x462] = 0xc0240000;
        local_410[0x463] = 0;
        local_410[0x464] = 0x403c0000;
        local_410[0x465] = 0;
        local_410[0x466] = 0xc03d0000;
        local_410[0x467] = 0;
        local_410[0x468] = 0x40430000;
        local_410[0x469] = 0;
        local_410[0x46a] = 0;
        local_410[0x46b] = 0;
        local_410[0x46c] = 0xc0518000;
        local_410[0x46d] = 0;
        local_410[0x46e] = 0xc0140000;
        local_410[0x46f] = 0;
        local_410[0x470] = 0x40360000;
        local_410[0x49a] = 0x3cf2cf96;
        local_410[0x49b] = 0x403afbb8;
        local_410[0x49c] = 0xb94d9408;
        local_410[0x49d] = 0x40351bc2;
        local_410[0x49e] = 1;
        local_410[0x4d7] = 8;
        local_410[0x49f] = 0;
        local_410[0x4a0] = 0xc0080000;
        local_410[0x4a1] = 0;
        local_410[0x4a2] = 0x403b0000;
        local_410[0x4a3] = 0;
        local_410[0x4a4] = 0xc0418000;
        local_410[0x4a5] = 0;
        local_410[0x4a6] = 0x40460000;
        local_410[0x4a7] = 0;
        local_410[0x4a8] = 0xc0100000;
        local_410[0x4a9] = 0;
        local_410[0x4aa] = 0xc0524000;
        local_410[0x4ab] = 0;
        local_410[0x4ac] = 0xc01c0000;
        local_410[0x4ad] = 0;
        local_410[0x4ae] = 0x40370000;
        *local_3e8 = 0x75b81301;
        local_3e8[1] = 0x403b8f37;
        local_3e8[2] = 0x8d15047d;
        local_3e8[3] = 0x3f7e3169;
        local_3e8[4] = 0;
        local_3e8[5] = 0x3ff00000;
        local_3e8[6] = 0xba732df5;
        local_3e8[7] = 0x403c4e2c;
        local_3e8[8] = 0x9551358;
        local_3e8[9] = 0x3f7e1460;
        local_3e8[10] = 0;
        local_3e8[0xb] = 0x3ff00000;
        local_3e8[0xc] = 0x3b8e4b88;
        local_3e8[0xd] = 0x403baba5;
        local_3e8[0xe] = 0x62648a54;
        local_3e8[0xf] = 0x3f7dabcf;
        local_3e8[0x10] = 0;
        local_3e8[0x11] = 0x3ff00000;
        local_3e8[0x12] = 0x78811b1e;
        local_3e8[0x13] = 0x403c975d;
        local_3e8[0x14] = 0x2efb4028;
        local_3e8[0x15] = 0x3f7b76f8;
        local_3e8[0x16] = 0;
        local_3e8[0x17] = 0x3ff00000;
        local_3e8[0x18] = 0xf1fddebe;
        local_3e8[0x19] = 0x403ddd5e;
        local_3e8[0x1a] = 0xc99d6d64;
        local_3e8[0x1b] = 0x3f7d0748;
        local_3e8[0x1c] = 0;
        local_3e8[0x1d] = 0x3ff00000;
        local_3e8[0x1e] = 0x8d8ec95c;
        local_3e8[0x1f] = 0x403b4440;
        local_3e8[0x20] = 0x3e769976;
        local_3e8[0x21] = 0x3f7f76f7;
        local_3e8[0x22] = 0;
        local_3e8[0x23] = 0x3ff00000;
        local_3e8[0x24] = 0x84230fd0;
        local_3e8[0x25] = 0x403b7347;
        local_3e8[0x26] = 0x31e4a98d;
        local_3e8[0x27] = 0x3f7b403d;
        local_3e8[0x28] = 0;
        local_3e8[0x29] = 0x3ff00000;
        local_3e8[0x2a] = 0xdd1a21ea;
        local_3e8[0x2b] = 0x40400041;
        local_3e8[0x2c] = 0x417c997b;
        local_3e8[0x2d] = 0x3f7ea578;
        local_3e8[0x2e] = 0;
        local_3e8[0x2f] = 0x3ff00000;
        local_3e8[0x30] = 0xdd1a21ea;
        local_3e8[0x31] = 0x403b3441;
        local_3e8[0x32] = 0xfab0be57;
        local_3e8[0x33] = 0x3f7e8bf8;
        local_3e8[0x34] = 0;
        local_3e8[0x35] = 0x3ff00000;
        local_3e8[0x36] = 0xc7e28241;
        local_3e8[0x37] = 0x403b1398;
        local_3e8[0x38] = 0x562b6bfb;
        local_3e8[0x39] = 0x3f7e0a0a;
        local_3e8[0x3a] = 0;
        local_3e8[0x3b] = 0x3ff00000;
        local_3e8[0x3c] = 0x9c38b04b;
        local_3e8[0x3d] = 0x403bb5f9;
        local_3e8[0x3e] = 0x4c3b4a8c;
        local_3e8[0x3f] = 0x3f7d9133;
        local_3e8[0x40] = 0;
        local_3e8[0x41] = 0x3ff00000;
        local_3e8[0x42] = 0x746887a9;
        local_3e8[0x43] = 0x403d5107;
        local_3e8[0x44] = 0xc4949169;
        local_3e8[0x45] = 0x3f7d9df7;
        local_3e8[0x46] = 0;
        local_3e8[0x47] = 0x3ff00000;
        local_3e8[0x48] = 0x352a8438;
        local_3e8[0x49] = 0x403cf07b;
        local_3e8[0x4a] = 0x21ac3360;
        local_3e8[0x4b] = 0x3f7b0ff2;
        local_3e8[0x4c] = 0;
        local_3e8[0x4d] = 0x3ff00000;
        local_3e8[0x4e] = 0xe410b631;
        local_3e8[0x4f] = 0x404080a0;
        local_3e8[0x50] = 0xde8e1dee;
        local_3e8[0x51] = 0x3f7af40b;
        local_3e8[0x52] = 0;
        local_3e8[0x53] = 0x3ff00000;
        local_3e8[0x54] = 0x3aa79bbb;
        local_3e8[0x55] = 0x403e46e4;
        local_3e8[0x56] = 0x86405ca3;
        local_3e8[0x57] = 0x3f7dd693;
        local_3e8[0x58] = 0;
        local_3e8[0x59] = 0x3ff00000;
        local_3e8[0x5a] = 0x1da7b0b4;
        local_3e8[0x5b] = 0x403adafe;
        local_3e8[0x5c] = 0x7c1a130d;
        local_3e8[0x5d] = 0x3f7b94f2;
        local_3e8[0x5e] = 0;
        local_3e8[0x5f] = 0x3ff00000;
        local_3e8[0x60] = 0x3d31b9b6;
        local_3e8[0x61] = 0x403d9161;
        local_3e8[0x62] = 0xf78daf6f;
        local_3e8[99] = 0x3f7c8631;
        local_3e8[100] = 0;
        local_3e8[0x65] = 0x3ff00000;
        local_3e8[0x66] = 0x5475a31a;
        local_3e8[0x67] = 0x403ee135;
        local_3e8[0x68] = 0xc4ba8d38;
        local_3e8[0x69] = 0x3f79ebfb;
        local_3e8[0x6a] = 0;
        local_3e8[0x6b] = 0x3ff00000;
        local_3e8[0x6c] = 0xa771c971;
        local_3e8[0x6d] = 0x40407474;
        local_3e8[0x6e] = 0xdd0b449;
        local_3e8[0x6f] = 0x3f7f59ce;
        local_3e8[0x70] = 0;
        local_3e8[0x71] = 0x3ff00000;
        local_3e8[0x72] = 0x3cf2cf96;
        local_3e8[0x73] = 0x403afbb8;
        local_3e8[0x74] = 0x29b1182a;
        local_3e8[0x75] = 0x3f7d2239;
        local_3e8[0x76] = 0;
        local_3e8[0x77] = 0x3ff00000;
        local_51c = 0x1f5be5da;
        local_518 = 0xc0001bd6;
        local_514 = 0x3d70a3d7;
        uStack_510 = 0x403b870a;
        local_50c = 1;
        local_504 = 0x40428000;
        local_4fc = 0x40100000;
        local_4f4 = 0x40310000;
        local_4ec = 0x40320000;
        local_4e4 = 0x40478000;
        local_4dc = 0x401c0000;
        local_4d4 = 0x40400000;
        local_4cc = 0x40410000;
        local_4c4 = 0xc02e0000;
        local_4bc = 0x40080000;
        local_4b4 = 0xc0360000;
        local_4ac = 0x403d0000;
        local_4a4 = 0xc0370000;
        local_49c = 0x402c0000;
        local_494 = 0x40180000;
        local_48c = 0xc0220000;
        local_484 = 0xc0180000;
        local_47c = 0xbff00000;
        local_474 = 0x3ff00000;
        local_46c = 0x40100000;
        local_40c = 0x1f5be5da;
        local_408 = 0xc0001bd6;
        local_404 = 0x36c665aa;
        uStack_400 = 0x3f872204;
        goto LAB_08054c3c;
      }
    }
    else if (param_4 == 2) {
      *local_3e4 = 0x7ae147ae;
      local_3e4[1] = 0x40d21fa4;
      local_3e4[2] = 0x9ee94aee;
      local_3e4[3] = 0x3f251c17;
      local_3e4[4] = 0;
      local_3e4[5] = 0x3ff00000;
      local_3e4[6] = 0x66666666;
      local_3e4[7] = 0x40ccfd86;
      local_3e4[8] = 0x1068e85;
      local_3e4[9] = 0x3f1abf8c;
      local_3e4[10] = 0;
      local_3e4[0xb] = 0x3ff00000;
      local_3e4[0xc] = 0x5c28f5c3;
      local_3e4[0xd] = 0x40d24e0f;
      local_3e4[0xe] = 0x26f5a6fa;
      local_3e4[0xf] = 0x3f2439a2;
      local_3e4[0x10] = 0;
      local_3e4[0x11] = 0x3ff00000;
      local_3e4[0x12] = 0x851eb852;
      local_3e4[0x13] = 0x40c8d2eb;
      local_3e4[0x14] = 0xe06fc809;
      local_3e4[0x15] = 0x3f0e1227;
      local_3e4[0x16] = 0;
      local_3e4[0x17] = 0x3ff00000;
      local_3e4[0x18] = 0;
      local_3e4[0x19] = 0x40d0d3e0;
      local_3e4[0x1a] = 0xb6516045;
      local_3e4[0x1b] = 0x3f1b20ed;
      local_3e4[0x1c] = 0;
      local_3e4[0x1d] = 0x3ff00000;
      local_3e4[0x1e] = 0x34b0e1b5;
      local_3e4[0x1f] = 0x3ff363f0;
      local_3e4[0x20] = 0x4c8f24cc;
      local_3e4[0x21] = 0x3fda952c;
      local_3e4[0x22] = 0;
      local_3e4[0x23] = 0x3ff00000;
      local_3e4[0x24] = 0x30fdcecd;
      local_3e4[0x25] = 0x3fe2b19d;
      local_3e4[0x26] = 0x8a0902de;
      local_3e4[0x27] = 0x3ff4a31f;
      local_3e4[0x28] = 0;
      local_3e4[0x29] = 0x3ff00000;
      local_3e4[0x2a] = 0x25303b31;
      local_3e4[0x2b] = 0x3fe1ef37;
      local_3e4[0x2c] = 0xa5c1c609;
      local_3e4[0x2d] = 0x3ff40e63;
      local_3e4[0x2e] = 0;
      local_3e4[0x2f] = 0x3ff00000;
      *local_410 = 0x277c45cc;
      local_410[1] = 0x4037d566;
      local_410[2] = 0x50efdc9c;
      local_410[3] = 0x4038f014;
      local_410[4] = 1;
      local_410[0x3d] = 8;
      local_410[5] = 0;
      local_410[6] = 0xc059c000;
      local_410[7] = 0;
      local_410[8] = 0xc03f0000;
      local_410[9] = 0;
      local_410[10] = 0x40550000;
      local_410[0xb] = 0;
      local_410[0xc] = 0x40430000;
      local_410[0xd] = 0;
      local_410[0xe] = 0x40220000;
      local_410[0xf] = 0;
      local_410[0x10] = 0x403b0000;
      local_410[0x11] = 0;
      local_410[0x12] = 0x40408000;
      local_410[0x13] = 0;
      local_410[0x14] = 0x402a0000;
      local_410[0x3e] = 0xdf266ba5;
      local_410[0x3f] = 0x40386b6c;
      local_410[0x40] = 0x2cf95d4f;
      local_410[0x41] = 0x40393bcf;
      local_410[0x42] = 1;
      local_410[0x7b] = 8;
      local_410[0x43] = 0;
      local_410[0x44] = 0xc058c000;
      local_410[0x45] = 0;
      local_410[0x46] = 0xc03f0000;
      local_410[0x47] = 0;
      local_410[0x48] = 0x40550000;
      local_410[0x49] = 0;
      local_410[0x4a] = 0x40430000;
      local_410[0x4b] = 0;
      local_410[0x4c] = 0x40180000;
      local_410[0x4d] = 0;
      local_410[0x4e] = 0x403b0000;
      local_410[0x4f] = 0;
      local_410[0x50] = 0x40408000;
      local_410[0x51] = 0;
      local_410[0x52] = 0x40280000;
      local_410[0x7c] = 0x99ae924f;
      local_410[0x7d] = 0x4037eb7c;
      local_410[0x7e] = 0x7d028a1e;
      local_410[0x7f] = 0x4038ef22;
      local_410[0x80] = 1;
      local_410[0xb9] = 8;
      local_410[0x81] = 0;
      local_410[0x82] = 0xc05bc000;
      local_410[0x83] = 0;
      local_410[0x84] = 0xc03e0000;
      local_410[0x85] = 0;
      local_410[0x86] = 0x40558000;
      local_410[0x87] = 0;
      local_410[0x88] = 0x40428000;
      local_410[0x89] = 0;
      local_410[0x8a] = 0x40100000;
      local_410[0x8b] = 0;
      local_410[0x8c] = 0x403b0000;
      local_410[0x8d] = 0;
      local_410[0x8e] = 0x40408000;
      local_410[0x8f] = 0;
      local_410[0x90] = 0x402c0000;
      local_410[0xba] = 0x12ad81ae;
      local_410[0xbb] = 0x4034a62c;
      local_410[0xbc] = 0xf7b9e061;
      local_410[0xbd] = 0x40397170;
      local_410[0xbe] = 1;
      local_410[0xf7] = 8;
      local_410[0xbf] = 0;
      local_410[0xc0] = 0xc05cc000;
      local_410[0xc1] = 0;
      local_410[0xc2] = 0xc0410000;
      local_410[0xc3] = 0;
      local_410[0xc4] = 0x40564000;
      local_410[0xc5] = 0;
      local_410[0xc6] = 0x40448000;
      local_410[199] = 0;
      local_410[200] = 0x40100000;
      local_410[0xc9] = 0;
      local_410[0xca] = 0x40410000;
      local_410[0xcb] = 0;
      local_410[0xcc] = 0x40428000;
      local_410[0xcd] = 0;
      local_410[0xce] = 0x40310000;
      local_410[0xf8] = 0x1ff2e48f;
      local_410[0xf9] = 0x4036d7d2;
      local_410[0xfa] = 0xf51ac9b0;
      local_410[0xfb] = 0x403d7510;
      local_410[0xfc] = 1;
      local_410[0x135] = 8;
      local_410[0xfd] = 0;
      local_410[0xfe] = 0xc0578000;
      local_410[0xff] = 0;
      local_410[0x100] = 0xc0448000;
      local_410[0x101] = 0;
      local_410[0x102] = 0x40548000;
      local_410[0x103] = 0;
      local_410[0x104] = 0x40460000;
      local_410[0x105] = 0;
      local_410[0x106] = 0x401c0000;
      local_410[0x107] = 0;
      local_410[0x108] = 0x40400000;
      local_410[0x109] = 0;
      local_410[0x10a] = 0x40428000;
      local_410[0x10b] = 0;
      local_410[0x10c] = 0x402a0000;
      local_410[0x136] = 0xc3c9eecc;
      local_410[0x137] = 0x403b4542;
      local_410[0x138] = 0x9a2c6690;
      local_410[0x139] = 0x403c96ce;
      local_410[0x13a] = 1;
      local_410[0x173] = 8;
      local_410[0x13b] = 0;
      local_410[0x13c] = 0xc0588000;
      local_410[0x13d] = 0;
      local_410[0x13e] = 0xc03f0000;
      local_410[0x13f] = 0;
      local_410[0x140] = 0x4055c000;
      local_410[0x141] = 0;
      local_410[0x142] = 0x40428000;
      local_410[0x143] = 0;
      local_410[0x144] = 0x3ff00000;
      local_410[0x145] = 0;
      local_410[0x146] = 0x403c0000;
      local_410[0x147] = 0;
      local_410[0x148] = 0x40418000;
      local_410[0x149] = 0;
      local_410[0x14a] = 0x402a0000;
      local_410[0x174] = 0x84cad57c;
      local_410[0x175] = 0x4037425f;
      local_410[0x176] = 0x5681ecd5;
      local_410[0x177] = 0x4039a860;
      local_410[0x178] = 1;
      local_410[0x1b1] = 8;
      local_410[0x179] = 0;
      local_410[0x17a] = 0xc05cc000;
      local_410[0x17b] = 0;
      local_410[0x17c] = 0xc0420000;
      local_410[0x17d] = 0;
      local_410[0x17e] = 0x40538000;
      local_410[0x17f] = 0;
      local_410[0x180] = 0x40450000;
      local_410[0x181] = 0;
      local_410[0x182] = 0x401c0000;
      local_410[0x183] = 0;
      local_410[0x184] = 0x403e0000;
      local_410[0x185] = 0;
      local_410[0x186] = 0x40428000;
      local_410[0x187] = 0;
      local_410[0x188] = 0x402e0000;
      local_410[0x1b2] = 0xa60d4563;
      local_410[0x1b3] = 0x40330061;
      local_410[0x1b4] = 0x4c836651;
      local_410[0x1b5] = 0x403bea32;
      local_410[0x1b6] = 1;
      local_410[0x1ef] = 8;
      local_410[0x1b7] = 0;
      local_410[0x1b8] = 0xc05e8000;
      local_410[0x1b9] = 0;
      local_410[0x1ba] = 0xc0438000;
      local_410[0x1bb] = 0;
      local_410[0x1bc] = 0x40544000;
      local_410[0x1bd] = 0;
      local_410[0x1be] = 0x40478000;
      local_410[0x1bf] = 0;
      local_410[0x1c0] = 0x40180000;
      local_410[0x1c1] = 0;
      local_410[0x1c2] = 0x40420000;
      local_410[0x1c3] = 0;
      local_410[0x1c4] = 0x40438000;
      local_410[0x1c5] = 0;
      local_410[0x1c6] = 0x40300000;
      local_410[0x1f0] = 0xbbc2b94e;
      local_410[0x1f1] = 0x40335c5c;
      local_410[0x1f2] = 0x6b50b0f2;
      local_410[499] = 0x403f0f9a;
      local_410[500] = 1;
      local_410[0x22d] = 8;
      local_410[0x1f5] = 0;
      local_410[0x1f6] = 0xc05b4000;
      local_410[0x1f7] = 0;
      local_410[0x1f8] = 0xc0380000;
      local_410[0x1f9] = 0;
      local_410[0x1fa] = 0x40550000;
      local_410[0x1fb] = 0;
      local_410[0x1fc] = 0x40418000;
      local_410[0x1fd] = 0;
      local_410[0x1fe] = 0x40140000;
      local_410[0x1ff] = 0;
      local_410[0x200] = 0x40390000;
      local_410[0x201] = 0;
      local_410[0x202] = 0x403e0000;
      local_410[0x203] = 0;
      local_410[0x204] = 0x40260000;
      local_410[0x22e] = 0xefdc9c4e;
      local_410[0x22f] = 0x4032fc50;
      local_410[0x230] = 0x193b3a69;
      local_410[0x231] = 0x4037151c;
      local_410[0x232] = 1;
      local_410[0x26b] = 8;
      local_410[0x233] = 0;
      local_410[0x234] = 0xc05c0000;
      local_410[0x235] = 0;
      local_410[0x236] = 0xc03d0000;
      local_410[0x237] = 0;
      local_410[0x238] = 0x40568000;
      local_410[0x239] = 0;
      local_410[0x23a] = 0x40428000;
      local_410[0x23b] = 0;
      local_410[0x23c] = 0x40140000;
      local_410[0x23d] = 0;
      local_410[0x23e] = 0x403b0000;
      local_410[0x23f] = 0;
      local_410[0x240] = 0x40418000;
      local_410[0x241] = 0;
      local_410[0x242] = 0x402a0000;
      local_410[0x26c] = 0x760bf5d8;
      local_410[0x26d] = 0x40361ec3;
      local_410[0x26e] = 0x46c764ae;
      local_410[0x26f] = 0x40399e20;
      local_410[0x270] = 1;
      local_410[0x2a9] = 8;
      local_410[0x271] = 0;
      local_410[0x272] = 0xc05a8000;
      local_410[0x273] = 0;
      local_410[0x274] = 0xc0408000;
      local_410[0x275] = 0;
      local_410[0x276] = 0x40578000;
      local_410[0x277] = 0;
      local_410[0x278] = 0x40430000;
      local_410[0x279] = 0;
      local_410[0x27a] = 0x40080000;
      local_410[0x27b] = 0;
      local_410[0x27c] = 0x403e0000;
      local_410[0x27d] = 0;
      local_410[0x27e] = 0x40428000;
      local_410[0x27f] = 0;
      local_410[0x280] = 0x40300000;
      local_410[0x2aa] = 0xe4a38327;
      local_410[0x2ab] = 0x403a39d5;
      local_410[0x2ac] = 0x346dc5d6;
      local_410[0x2ad] = 0x403baf80;
      local_410[0x2ae] = 1;
      local_410[0x2e7] = 8;
      local_410[0x2af] = 0;
      local_410[0x2b0] = 0xc05ec000;
      local_410[0x2b1] = 0;
      local_410[0x2b2] = 0xc0410000;
      local_410[0x2b3] = 0;
      local_410[0x2b4] = 0x4051c000;
      local_410[0x2b5] = 0;
      local_410[0x2b6] = 0x40468000;
      local_410[0x2b7] = 0;
      local_410[0x2b8] = 0x40200000;
      local_410[0x2b9] = 0;
      local_410[0x2ba] = 0x40400000;
      local_410[699] = 0;
      local_410[700] = 0x40418000;
      local_410[0x2bd] = 0;
      local_410[0x2be] = 0x402a0000;
      local_410[0x2e8] = 0xef9db22d;
      local_410[0x2e9] = 0x402b96a7;
      local_410[0x2ea] = 0x7c45cbbc;
      local_410[0x2eb] = 0x403bee27;
      local_410[0x2ec] = 1;
      local_410[0x325] = 8;
      local_410[0x2ed] = 0;
      local_410[0x2ee] = 0xc05dc000;
      local_410[0x2ef] = 0;
      local_410[0x2f0] = 0xc0428000;
      local_410[0x2f1] = 0;
      local_410[0x2f2] = 0x40578000;
      local_410[0x2f3] = 0;
      local_410[0x2f4] = 0x40448000;
      local_410[0x2f5] = 0;
      local_410[0x2f6] = 0x401c0000;
      local_410[0x2f7] = 0;
      local_410[0x2f8] = 0x403d0000;
      local_410[0x2f9] = 0;
      local_410[0x2fa] = 0x40438000;
      local_410[0x2fb] = 0;
      local_410[0x2fc] = 0x40300000;
      local_410[0x326] = 0x350092cd;
      local_410[0x327] = 0x403904b5;
      local_410[0x328] = 0xba1f4b2;
      local_410[0x329] = 0x403cc3ea;
      local_410[0x32a] = 1;
      local_410[0x363] = 8;
      local_410[0x32b] = 0;
      local_410[0x32c] = 0xc0588000;
      local_410[0x32d] = 0;
      local_410[0x32e] = 0xc03c0000;
      local_410[0x32f] = 0;
      local_410[0x330] = 0x4056c000;
      local_410[0x331] = 0;
      local_410[0x332] = 0x40400000;
      local_410[0x333] = 0;
      local_410[0x334] = 0x401c0000;
      local_410[0x335] = 0;
      local_410[0x336] = 0x40380000;
      local_410[0x337] = 0;
      local_410[0x338] = 0x40410000;
      local_410[0x339] = 0;
      local_410[0x33a] = 0x402a0000;
      local_410[0x364] = 0x3cb3e575;
      local_410[0x365] = 0x403aa60f;
      local_410[0x366] = 0x13e81451;
      local_410[0x367] = 0x4037ea79;
      local_410[0x368] = 1;
      local_410[0x3a1] = 8;
      local_410[0x369] = 0;
      local_410[0x36a] = 0xc05e8000;
      local_410[0x36b] = 0;
      local_410[0x36c] = 0xc0350000;
      local_410[0x36d] = 0;
      local_410[0x36e] = 0x40538000;
      local_410[0x36f] = 0;
      local_410[0x370] = 0x403d0000;
      local_410[0x371] = 0;
      local_410[0x372] = 0x40200000;
      local_410[0x373] = 0;
      local_410[0x374] = 0x40370000;
      local_410[0x375] = 0;
      local_410[0x376] = 0x403f0000;
      local_410[0x377] = 0;
      local_410[0x378] = 0x40320000;
      local_410[0x3a2] = 0xf94855da;
      local_410[0x3a3] = 0x402cc549;
      local_410[0x3a4] = 0x3b8e4b88;
      local_410[0x3a5] = 0x403743a5;
      local_410[0x3a6] = 1;
      local_410[0x3df] = 8;
      local_410[0x3a7] = 0;
      local_410[0x3a8] = 0xc05cc000;
      local_410[0x3a9] = 0;
      local_410[0x3aa] = 0xc03e0000;
      local_410[0x3ab] = 0;
      local_410[0x3ac] = 0x40538000;
      local_410[0x3ad] = 0;
      local_410[0x3ae] = 0x40438000;
      local_410[0x3af] = 0;
      local_410[0x3b0] = 0x40180000;
      local_410[0x3b1] = 0;
      local_410[0x3b2] = 0x403c0000;
      local_410[0x3b3] = 0;
      local_410[0x3b4] = 0x40408000;
      local_410[0x3b5] = 0;
      local_410[0x3b6] = 0x402a0000;
      local_410[0x3e0] = 0x97f62b6b;
      local_410[0x3e1] = 0x4030e3dd;
      local_410[0x3e2] = 0x2253111f;
      local_410[0x3e3] = 0x40399e89;
      local_410[0x3e4] = 1;
      local_410[0x41d] = 8;
      local_410[0x3e5] = 0;
      local_410[0x3e6] = 0xc05cc000;
      local_410[999] = 0;
      local_410[1000] = 0xc0408000;
      local_410[0x3e9] = 0;
      local_410[0x3ea] = 0x4054c000;
      local_410[0x3eb] = 0;
      local_410[0x3ec] = 0x40440000;
      local_410[0x3ed] = 0;
      local_410[0x3ee] = 0x40000000;
      local_410[0x3ef] = 0;
      local_410[0x3f0] = 0x403d0000;
      local_410[0x3f1] = 0;
      local_410[0x3f2] = 0x40410000;
      local_410[0x3f3] = 0;
      local_410[0x3f4] = 0x402c0000;
      local_410[0x41e] = 0xb05faebc;
      local_410[0x41f] = 0x4031f61b;
      local_410[0x420] = 0xc99ae925;
      local_410[0x421] = 0x403acb37;
      local_410[0x422] = 1;
      local_410[0x45b] = 8;
      local_410[0x423] = 0;
      local_410[0x424] = 0xc05ec000;
      local_410[0x425] = 0;
      local_410[0x426] = 0xc03e0000;
      local_410[0x427] = 0;
      local_410[0x428] = 0x40554000;
      local_410[0x429] = 0;
      local_410[0x42a] = 0x40438000;
      local_410[0x42b] = 0;
      local_410[0x42c] = 0x40080000;
      local_410[0x42d] = 0;
      local_410[0x42e] = 0x40400000;
      local_410[0x42f] = 0;
      local_410[0x430] = 0x40420000;
      local_410[0x431] = 0;
      local_410[0x432] = 0x40320000;
      local_410[0x45c] = 0x789613d3;
      local_410[0x45d] = 0x4031a140;
      local_410[0x45e] = 0xc5974e66;
      local_410[0x45f] = 0x403c66c4;
      local_410[0x460] = 1;
      local_410[0x499] = 8;
      local_410[0x461] = 0;
      local_410[0x462] = 0xc05e0000;
      local_410[0x463] = 0;
      local_410[0x464] = 0xc03e0000;
      local_410[0x465] = 0;
      local_410[0x466] = 0x40534000;
      local_410[0x467] = 0;
      local_410[0x468] = 0x40450000;
      local_410[0x469] = 0;
      local_410[0x46a] = 0x40240000;
      local_410[0x46b] = 0;
      local_410[0x46c] = 0x403f0000;
      local_410[0x46d] = 0;
      local_410[0x46e] = 0x40408000;
      local_410[0x46f] = 0;
      local_410[0x470] = 0x402c0000;
      local_410[0x49a] = 0xb1465e89;
      local_410[0x49b] = 0x40319adc;
      local_410[0x49c] = 0x2bd3c361;
      local_410[0x49d] = 0x403b0965;
      local_410[0x49e] = 1;
      local_410[0x4d7] = 8;
      local_410[0x49f] = 0;
      local_410[0x4a0] = 0xc059c000;
      local_410[0x4a1] = 0;
      local_410[0x4a2] = 0xc03b0000;
      local_410[0x4a3] = 0;
      local_410[0x4a4] = 0x40548000;
      local_410[0x4a5] = 0;
      local_410[0x4a6] = 0x40408000;
      local_410[0x4a7] = 0;
      local_410[0x4a8] = 0x3ff00000;
      local_410[0x4a9] = 0;
      local_410[0x4aa] = 0x403b0000;
      local_410[0x4ab] = 0;
      local_410[0x4ac] = 0x403f0000;
      local_410[0x4ad] = 0;
      local_410[0x4ae] = 0x402e0000;
      *local_3e8 = 0x277c45cc;
      local_3e8[1] = 0x4037d566;
      local_3e8[2] = 0x49c2eca4;
      local_3e8[3] = 0x3f853179;
      local_3e8[4] = 0;
      local_3e8[5] = 0x3ff00000;
      local_3e8[6] = 0xdf266ba5;
      local_3e8[7] = 0x40386b6c;
      local_3e8[8] = 0x4db39213;
      local_3e8[9] = 0x3f85627d;
      local_3e8[10] = 0;
      local_3e8[0xb] = 0x3ff00000;
      local_3e8[0xc] = 0x99ae924f;
      local_3e8[0xd] = 0x4037eb7c;
      local_3e8[0xe] = 0xa48255db;
      local_3e8[0xf] = 0x3f84e3d3;
      local_3e8[0x10] = 0;
      local_3e8[0x11] = 0x3ff00000;
      local_3e8[0x12] = 0x12ad81ae;
      local_3e8[0x13] = 0x4034a62c;
      local_3e8[0x14] = 0x4e66f3de;
      local_3e8[0x15] = 0x3f82c643;
      local_3e8[0x16] = 0;
      local_3e8[0x17] = 0x3ff00000;
      local_3e8[0x18] = 0x1ff2e48f;
      local_3e8[0x19] = 0x4036d7d2;
      local_3e8[0x1a] = 0x3a119eb9;
      local_3e8[0x1b] = 0x3f83be22;
      local_3e8[0x1c] = 0;
      local_3e8[0x1d] = 0x3ff00000;
      local_3e8[0x1e] = 0xc3c9eecc;
      local_3e8[0x1f] = 0x403b4542;
      local_3e8[0x20] = 0x8087fab6;
      local_3e8[0x21] = 0x3f84c485;
      local_3e8[0x22] = 0;
      local_3e8[0x23] = 0x3ff00000;
      local_3e8[0x24] = 0x84cad57c;
      local_3e8[0x25] = 0x4037425f;
      local_3e8[0x26] = 0x3243f4f7;
      local_3e8[0x27] = 0x3f83e705;
      local_3e8[0x28] = 0;
      local_3e8[0x29] = 0x3ff00000;
      local_3e8[0x2a] = 0xa60d4563;
      local_3e8[0x2b] = 0x40330061;
      local_3e8[0x2c] = 0xe3bf2ca6;
      local_3e8[0x2d] = 0x3f825746;
      local_3e8[0x2e] = 0;
      local_3e8[0x2f] = 0x3ff00000;
      local_3e8[0x30] = 0xbbc2b94e;
      local_3e8[0x31] = 0x40335c5c;
      local_3e8[0x32] = 0x9e90cf46;
      local_3e8[0x33] = 0x3f866ae0;
      local_3e8[0x34] = 0;
      local_3e8[0x35] = 0x3ff00000;
      local_3e8[0x36] = 0xefdc9c4e;
      local_3e8[0x37] = 0x4032fc50;
      local_3e8[0x38] = 0xb1ddbbbb;
      local_3e8[0x39] = 0x3f846e29;
      local_3e8[0x3a] = 0;
      local_3e8[0x3b] = 0x3ff00000;
      local_3e8[0x3c] = 0x760bf5d8;
      local_3e8[0x3d] = 0x40361ec3;
      local_3e8[0x3e] = 0xe348ba2e;
      local_3e8[0x3f] = 0x3f834e48;
      local_3e8[0x40] = 0;
      local_3e8[0x41] = 0x3ff00000;
      local_3e8[0x42] = 0xe4a38327;
      local_3e8[0x43] = 0x403a39d5;
      local_3e8[0x44] = 0x7910c937;
      local_3e8[0x45] = 0x3f84482b;
      local_3e8[0x46] = 0;
      local_3e8[0x47] = 0x3ff00000;
      local_3e8[0x48] = 0xef9db22d;
      local_3e8[0x49] = 0x402b96a7;
      local_3e8[0x4a] = 0xea8a2a99;
      local_3e8[0x4b] = 0x3f82acbc;
      local_3e8[0x4c] = 0;
      local_3e8[0x4d] = 0x3ff00000;
      local_3e8[0x4e] = 0x350092cd;
      local_3e8[0x4f] = 0x403904b5;
      local_3e8[0x50] = 0x9fd2c3b2;
      local_3e8[0x51] = 0x3f858181;
      local_3e8[0x52] = 0;
      local_3e8[0x53] = 0x3ff00000;
      local_3e8[0x54] = 0x3cb3e575;
      local_3e8[0x55] = 0x403aa60f;
      local_3e8[0x56] = 0x97bfa4c6;
      local_3e8[0x57] = 0x3f8683c2;
      local_3e8[0x58] = 0;
      local_3e8[0x59] = 0x3ff00000;
      local_3e8[0x5a] = 0xf94855da;
      local_3e8[0x5b] = 0x402cc549;
      local_3e8[0x5c] = 0x68dc3779;
      local_3e8[0x5d] = 0x3f85367c;
      local_3e8[0x5e] = 0;
      local_3e8[0x5f] = 0x3ff00000;
      local_3e8[0x60] = 0x97f62b6b;
      local_3e8[0x61] = 0x4030e3dd;
      local_3e8[0x62] = 0xd3d20ae0;
      local_3e8[99] = 0x3f845f1a;
      local_3e8[100] = 0;
      local_3e8[0x65] = 0x3ff00000;
      local_3e8[0x66] = 0xb05faebc;
      local_3e8[0x67] = 0x4031f61b;
      local_3e8[0x68] = 0xc84028c3;
      local_3e8[0x69] = 0x3f83533d;
      local_3e8[0x6a] = 0;
      local_3e8[0x6b] = 0x3ff00000;
      local_3e8[0x6c] = 0x789613d3;
      local_3e8[0x6d] = 0x4031a140;
      local_3e8[0x6e] = 0x88b13f0;
      local_3e8[0x6f] = 0x3f848794;
      local_3e8[0x70] = 0;
      local_3e8[0x71] = 0x3ff00000;
      local_3e8[0x72] = 0xb1465e89;
      local_3e8[0x73] = 0x40319adc;
      local_3e8[0x74] = 0x65c3a938;
      local_3e8[0x75] = 0x3f85ef70;
      local_3e8[0x76] = 0;
      local_3e8[0x77] = 0x3ff00000;
      local_51c = 0xe2328f9f;
      local_518 = 0x3ff21002;
      local_514 = 0xcb535009;
      uStack_510 = 0x40241ad6;
      local_50c = 0xffffffff;
      local_504 = 0xc03f0000;
      local_4fc = 0xc0410000;
      local_4f4 = 0x402c0000;
      local_4ec = 0xc0180000;
      local_4e4 = 0x40280000;
      local_4dc = 0x40330000;
      local_4d4 = 0xc0310000;
      local_4cc = 0x40140000;
      local_4c4 = 0x402c0000;
      local_4bc = 0xc0200000;
      local_4b4 = 0x40340000;
      local_4ac = 0x40200000;
      local_4a4 = 0x402c0000;
      local_49c = 0xbff00000;
      local_494 = 0xc0240000;
      local_48c = 0xc02a0000;
      local_484 = 0xc0320000;
      local_47c = 0x40240000;
      local_474 = 0x40180000;
      local_46c = 0xc0370000;
      local_40c = 0xe2328f9f;
      local_408 = 0xbff21002;
      local_404 = 0xf3e6165;
      uStack_400 = 0x3faa41a4;
      goto LAB_08054c3c;
    }
    *local_3e4 = 0x28f5c28f;
    local_3e4[1] = 0x40d1bfec;
    local_3e4[2] = 0x65b4e5a5;
    local_3e4[3] = 0x3f22cac8;
    local_3e4[4] = 0;
    local_3e4[5] = 0x3ff00000;
    local_3e4[6] = 0xa3d70a4;
    local_3e4[7] = 0x40cd5d77;
    local_3e4[8] = 0x3c35bf6d;
    local_3e4[9] = 0x3f19bd83;
    local_3e4[10] = 0;
    local_3e4[0xb] = 0x3ff00000;
    local_3e4[0xc] = 0xa3d70a4;
    local_3e4[0xd] = 0x40d208e7;
    local_3e4[0xe] = 0xf99bf920;
    local_3e4[0xf] = 0x3f22a262;
    local_3e4[0x10] = 0;
    local_3e4[0x11] = 0x3ff00000;
    local_3e4[0x12] = 0x851eb852;
    local_3e4[0x13] = 0x40c8d2eb;
    local_3e4[0x14] = 0xe06fc809;
    local_3e4[0x15] = 0x3f0e1227;
    local_3e4[0x16] = 0;
    local_3e4[0x17] = 0x3ff00000;
    local_3e4[0x18] = 0;
    local_3e4[0x19] = 0x40d0d3e0;
    local_3e4[0x1a] = 0xb6516045;
    local_3e4[0x1b] = 0x3f1b20ed;
    local_3e4[0x1c] = 0;
    local_3e4[0x1d] = 0x3ff00000;
    local_3e4[0x1e] = 0x2f5dbb9d;
    local_3e4[0x1f] = 0x3ff3114d;
    local_3e4[0x20] = 0x8235cfc6;
    local_3e4[0x21] = 0x3fdade43;
    local_3e4[0x22] = 0;
    local_3e4[0x23] = 0x3ff00000;
    local_3e4[0x24] = 0xe5ba039c;
    local_3e4[0x25] = 0x3fe2dbd9;
    local_3e4[0x26] = 0x195464dc;
    local_3e4[0x27] = 0x3ff45dc6;
    local_3e4[0x28] = 0;
    local_3e4[0x29] = 0x3ff00000;
    local_3e4[0x2a] = 0xfc074cfb;
    local_3e4[0x2b] = 0x3fe1f52b;
    local_3e4[0x2c] = 0xd87b56b8;
    local_3e4[0x2d] = 0x3ff4050b;
    local_3e4[0x2e] = 0;
    local_3e4[0x2f] = 0x3ff00000;
    *local_410 = 0x75b81301;
    local_410[1] = 0x403b8f37;
    local_410[2] = 0x6d4801f7;
    local_410[3] = 0x4035e4e2;
    local_410[4] = 1;
    local_410[0x3d] = 8;
    local_410[5] = 0;
    local_410[6] = 0xc0080000;
    local_410[7] = 0;
    local_410[8] = 0x40380000;
    local_410[9] = 0;
    local_410[10] = 0xc0410000;
    local_410[0xb] = 0;
    local_410[0xc] = 0x40460000;
    local_410[0xd] = 0;
    local_410[0xe] = 0xbff00000;
    local_410[0xf] = 0;
    local_410[0x10] = 0xc0520000;
    local_410[0x11] = 0;
    local_410[0x12] = 0xc01c0000;
    local_410[0x13] = 0;
    local_410[0x14] = 0x40340000;
    local_410[0x3e] = 0xba732df5;
    local_410[0x3f] = 0x403c4e2c;
    local_410[0x40] = 0x92f6e829;
    local_410[0x41] = 0x403550c6;
    local_410[0x42] = 1;
    local_410[0x7b] = 8;
    local_410[0x43] = 0;
    local_410[0x44] = 0xc02c0000;
    local_410[0x45] = 0;
    local_410[0x46] = 0x40408000;
    local_410[0x47] = 0;
    local_410[0x48] = 0xc03c0000;
    local_410[0x49] = 0;
    local_410[0x4a] = 0x40420000;
    local_410[0x4b] = 0;
    local_410[0x4c] = 0;
    local_410[0x4d] = 0;
    local_410[0x4e] = 0xc0524000;
    local_410[0x4f] = 0;
    local_410[0x50] = 0xc01c0000;
    local_410[0x51] = 0;
    local_410[0x52] = 0x403a0000;
    local_410[0x7c] = 0x3b8e4b88;
    local_410[0x7d] = 0x403baba5;
    local_410[0x7e] = 0x1a75cd0c;
    local_410[0x7f] = 0x4035c969;
    local_410[0x80] = 1;
    local_410[0xb9] = 8;
    local_410[0x81] = 0;
    local_410[0x82] = 0xc01c0000;
    local_410[0x83] = 0;
    local_410[0x84] = 0x40420000;
    local_410[0x85] = 0;
    local_410[0x86] = 0xc0410000;
    local_410[0x87] = 0;
    local_410[0x88] = 0x40408000;
    local_410[0x89] = 0;
    local_410[0x8a] = 0;
    local_410[0x8b] = 0;
    local_410[0x8c] = 0xc0520000;
    local_410[0x8d] = 0;
    local_410[0x8e] = 0xc0140000;
    local_410[0x8f] = 0;
    local_410[0x90] = 0x403d0000;
    local_410[0xba] = 0x78811b1e;
    local_410[0xbb] = 0x403c975d;
    local_410[0xbc] = 0xe1da7b0b;
    local_410[0xbd] = 0x4035f1af;
    local_410[0xbe] = 1;
    local_410[0xf7] = 8;
    local_410[0xbf] = 0;
    local_410[0xc0] = 0xc0140000;
    local_410[0xc1] = 0;
    local_410[0xc2] = 0x40440000;
    local_410[0xc3] = 0;
    local_410[0xc4] = 0xc0438000;
    local_410[0xc5] = 0;
    local_410[0xc6] = 0x40420000;
    local_410[199] = 0;
    local_410[200] = 0xc0000000;
    local_410[0xc9] = 0;
    local_410[0xca] = 0xc0530000;
    local_410[0xcb] = 0;
    local_410[0xcc] = 0xc0200000;
    local_410[0xcd] = 0;
    local_410[0xce] = 0x403f0000;
    local_410[0xf8] = 0xf1fddebe;
    local_410[0xf9] = 0x403ddd5e;
    local_410[0xfa] = 0x17d6b65b;
    local_410[0xfb] = 0x40374d09;
    local_410[0xfc] = 1;
    local_410[0x135] = 8;
    local_410[0xfd] = 0;
    local_410[0xfe] = 0xc02a0000;
    local_410[0xff] = 0;
    local_410[0x100] = 0x40448000;
    local_410[0x101] = 0;
    local_410[0x102] = 0xc03f0000;
    local_410[0x103] = 0;
    local_410[0x104] = 0x40408000;
    local_410[0x105] = 0;
    local_410[0x106] = 0xc0000000;
    local_410[0x107] = 0;
    local_410[0x108] = 0xc0524000;
    local_410[0x109] = 0;
    local_410[0x10a] = 0xc0220000;
    local_410[0x10b] = 0;
    local_410[0x10c] = 0x403d0000;
    local_410[0x136] = 0x8d8ec95c;
    local_410[0x137] = 0x403b4440;
    local_410[0x138] = 0xb256ffc1;
    local_410[0x139] = 0x40367b63;
    local_410[0x13a] = 1;
    local_410[0x173] = 8;
    local_410[0x13b] = 0;
    local_410[0x13c] = 0xc0220000;
    local_410[0x13d] = 0;
    local_410[0x13e] = 0x40410000;
    local_410[0x13f] = 0;
    local_410[0x140] = 0xc03f0000;
    local_410[0x141] = 0;
    local_410[0x142] = 0x403e0000;
    local_410[0x143] = 0;
    local_410[0x144] = 0x3ff00000;
    local_410[0x145] = 0;
    local_410[0x146] = 0xc0510000;
    local_410[0x147] = 0;
    local_410[0x148] = 0xc0100000;
    local_410[0x149] = 0;
    local_410[0x14a] = 0x403e0000;
    local_410[0x174] = 0x84230fd0;
    local_410[0x175] = 0x403b7347;
    local_410[0x176] = 0xd42c3c9f;
    local_410[0x177] = 0x40348e9a;
    local_410[0x178] = 1;
    local_410[0x1b1] = 8;
    local_410[0x179] = 0;
    local_410[0x17a] = 0xc0260000;
    local_410[0x17b] = 0;
    local_410[0x17c] = 0x40400000;
    local_410[0x17d] = 0;
    local_410[0x17e] = 0xc0418000;
    local_410[0x17f] = 0;
    local_410[0x180] = 0x40460000;
    local_410[0x181] = 0;
    local_410[0x182] = 0x40000000;
    local_410[0x183] = 0;
    local_410[0x184] = 0xc053c000;
    local_410[0x185] = 0;
    local_410[0x186] = 0xc0080000;
    local_410[0x187] = 0;
    local_410[0x188] = 0x403b0000;
    local_410[0x1b2] = 0xdd1a21ea;
    local_410[0x1b3] = 0x40400041;
    local_410[0x1b4] = 0x1d7dbf48;
    local_410[0x1b5] = 0x40380f38;
    local_410[0x1b6] = 1;
    local_410[0x1ef] = 8;
    local_410[0x1b7] = 0;
    local_410[0x1b8] = 0xc0180000;
    local_410[0x1b9] = 0;
    local_410[0x1ba] = 0x403f0000;
    local_410[0x1bb] = 0;
    local_410[0x1bc] = 0xc03f0000;
    local_410[0x1bd] = 0;
    local_410[0x1be] = 0x40428000;
    local_410[0x1bf] = 0;
    local_410[0x1c0] = 0xc0100000;
    local_410[0x1c1] = 0;
    local_410[0x1c2] = 0xc0510000;
    local_410[0x1c3] = 0;
    local_410[0x1c4] = 0xc0140000;
    local_410[0x1c5] = 0;
    local_410[0x1c6] = 0x403b0000;
    local_410[0x1f0] = 0xdd1a21ea;
    local_410[0x1f1] = 0x403b3441;
    local_410[0x1f2] = 0xd0678c0;
    local_410[499] = 0x40353bfd;
    local_410[500] = 1;
    local_410[0x22d] = 8;
    local_410[0x1f5] = 0;
    local_410[0x1f6] = 0xc0240000;
    local_410[0x1f7] = 0;
    local_410[0x1f8] = 0x403f0000;
    local_410[0x1f9] = 0;
    local_410[0x1fa] = 0xc03c0000;
    local_410[0x1fb] = 0;
    local_410[0x1fc] = 0x40428000;
    local_410[0x1fd] = 0;
    local_410[0x1fe] = 0xc0080000;
    local_410[0x1ff] = 0;
    local_410[0x200] = 0xc051c000;
    local_410[0x201] = 0;
    local_410[0x202] = 0xc01c0000;
    local_410[0x203] = 0;
    local_410[0x204] = 0x40390000;
    local_410[0x22e] = 0xc7e28241;
    local_410[0x22f] = 0x403b1398;
    local_410[0x230] = 0xbd273d5c;
    local_410[0x231] = 0x40356c6f;
    local_410[0x232] = 1;
    local_410[0x26b] = 8;
    local_410[0x233] = 0;
    local_410[0x234] = 0xc0280000;
    local_410[0x235] = 0;
    local_410[0x236] = 0x40420000;
    local_410[0x237] = 0;
    local_410[0x238] = 0xc03c0000;
    local_410[0x239] = 0;
    local_410[0x23a] = 0x40408000;
    local_410[0x23b] = 0;
    local_410[0x23c] = 0xc0080000;
    local_410[0x23d] = 0;
    local_410[0x23e] = 0xc051c000;
    local_410[0x23f] = 0;
    local_410[0x240] = 0xc0140000;
    local_410[0x241] = 0;
    local_410[0x242] = 0x403e0000;
    local_410[0x26c] = 0x9c38b04b;
    local_410[0x26d] = 0x403bb5f9;
    local_410[0x26e] = 0x244a6224;
    local_410[0x26f] = 0x4035dbd1;
    local_410[0x270] = 1;
    local_410[0x2a9] = 8;
    local_410[0x271] = 0;
    local_410[0x272] = 0xc01c0000;
    local_410[0x273] = 0;
    local_410[0x274] = 0x403f0000;
    local_410[0x275] = 0;
    local_410[0x276] = 0xc0408000;
    local_410[0x277] = 0;
    local_410[0x278] = 0x40430000;
    local_410[0x279] = 0;
    local_410[0x27a] = 0;
    local_410[0x27b] = 0;
    local_410[0x27c] = 0xc0524000;
    local_410[0x27d] = 0;
    local_410[0x27e] = 0xc0080000;
    local_410[0x27f] = 0;
    local_410[0x280] = 0x403a0000;
    local_410[0x2aa] = 0x746887a9;
    local_410[0x2ab] = 0x403d5107;
    local_410[0x2ac] = 0x877ee4e2;
    local_410[0x2ad] = 0x403648a2;
    local_410[0x2ae] = 1;
    local_410[0x2e7] = 8;
    local_410[0x2af] = 0;
    local_410[0x2b0] = 0xc0100000;
    local_410[0x2b1] = 0;
    local_410[0x2b2] = 0x40418000;
    local_410[0x2b3] = 0;
    local_410[0x2b4] = 0xc0440000;
    local_410[0x2b5] = 0;
    local_410[0x2b6] = 0x40410000;
    local_410[0x2b7] = 0;
    local_410[0x2b8] = 0x40100000;
    local_410[0x2b9] = 0;
    local_410[0x2ba] = 0xc051c000;
    local_410[699] = 0;
    local_410[700] = 0xc01c0000;
    local_410[0x2bd] = 0;
    local_410[0x2be] = 0x403d0000;
    local_410[0x2e8] = 0x352a8438;
    local_410[0x2e9] = 0x403cf07b;
    local_410[0x2ea] = 0xaa64c2f8;
    local_410[0x2eb] = 0x40351460;
    local_410[0x2ec] = 1;
    local_410[0x325] = 8;
    local_410[0x2ed] = 0;
    local_410[0x2ee] = 0xc0180000;
    local_410[0x2ef] = 0;
    local_410[0x2f0] = 0x403f0000;
    local_410[0x2f1] = 0;
    local_410[0x2f2] = 0xc0438000;
    local_410[0x2f3] = 0;
    local_410[0x2f4] = 0x40460000;
    local_410[0x2f5] = 0;
    local_410[0x2f6] = 0x40080000;
    local_410[0x2f7] = 0;
    local_410[0x2f8] = 0xc053c000;
    local_410[0x2f9] = 0;
    local_410[0x2fa] = 0xbff00000;
    local_410[0x2fb] = 0;
    local_410[0x2fc] = 0x403b0000;
    local_410[0x326] = 0xe410b631;
    local_410[0x327] = 0x404080a0;
    local_410[0x328] = 0xad03d9b;
    local_410[0x329] = 0x4038210c;
    local_410[0x32a] = 1;
    local_410[0x363] = 8;
    local_410[0x32b] = 0;
    local_410[0x32c] = 0xc01c0000;
    local_410[0x32d] = 0;
    local_410[0x32e] = 0x40410000;
    local_410[0x32f] = 0;
    local_410[0x330] = 0xc0408000;
    local_410[0x331] = 0;
    local_410[0x332] = 0x40468000;
    local_410[0x333] = 0;
    local_410[0x334] = 0xc01c0000;
    local_410[0x335] = 0;
    local_410[0x336] = 0xc0534000;
    local_410[0x337] = 0;
    local_410[0x338] = 0xc0140000;
    local_410[0x339] = 0;
    local_410[0x33a] = 0x403c0000;
    local_410[0x364] = 0x3aa79bbb;
    local_410[0x365] = 0x403e46e4;
    local_410[0x366] = 0x7967caea;
    local_410[0x367] = 0x4038ac1e;
    local_410[0x368] = 1;
    local_410[0x3a1] = 8;
    local_410[0x369] = 0;
    local_410[0x36a] = 0xc0140000;
    local_410[0x36b] = 0;
    local_410[0x36c] = 0x40408000;
    local_410[0x36d] = 0;
    local_410[0x36e] = 0xc0430000;
    local_410[0x36f] = 0;
    local_410[0x370] = 0x40440000;
    local_410[0x371] = 0;
    local_410[0x372] = 0;
    local_410[0x373] = 0;
    local_410[0x374] = 0xc0518000;
    local_410[0x375] = 0;
    local_410[0x376] = 0xc0220000;
    local_410[0x377] = 0;
    local_410[0x378] = 0x40350000;
    local_410[0x3a2] = 0x1da7b0b4;
    local_410[0x3a3] = 0x403adafe;
    local_410[0x3a4] = 0x930be0df;
    local_410[0x3a5] = 0x403592a9;
    local_410[0x3a6] = 1;
    local_410[0x3df] = 8;
    local_410[0x3a7] = 0;
    local_410[0x3a8] = 0xc0280000;
    local_410[0x3a9] = 0;
    local_410[0x3aa] = 0x40428000;
    local_410[0x3ab] = 0;
    local_410[0x3ac] = 0xc0408000;
    local_410[0x3ad] = 0;
    local_410[0x3ae] = 0x40438000;
    local_410[0x3af] = 0;
    local_410[0x3b0] = 0xbff00000;
    local_410[0x3b1] = 0;
    local_410[0x3b2] = 0xc053c000;
    local_410[0x3b3] = 0;
    local_410[0x3b4] = 0xc0220000;
    local_410[0x3b5] = 0;
    local_410[0x3b6] = 0x403b0000;
    local_410[0x3e0] = 0x3d31b9b6;
    local_410[0x3e1] = 0x403d9161;
    local_410[0x3e2] = 0x83cf2cf9;
    local_410[0x3e3] = 0x4037c3bb;
    local_410[0x3e4] = 1;
    local_410[0x41d] = 8;
    local_410[0x3e5] = 0;
    local_410[0x3e6] = 0xc01c0000;
    local_410[999] = 0;
    local_410[1000] = 0x403c0000;
    local_410[0x3e9] = 0;
    local_410[0x3ea] = 0xc0428000;
    local_410[0x3eb] = 0;
    local_410[0x3ec] = 0x40440000;
    local_410[0x3ed] = 0;
    local_410[0x3ee] = 0x40140000;
    local_410[0x3ef] = 0;
    local_410[0x3f0] = 0xc053c000;
    local_410[0x3f1] = 0;
    local_410[0x3f2] = 0xc01c0000;
    local_410[0x3f3] = 0;
    local_410[0x3f4] = 0x403a0000;
    local_410[0x41e] = 0x5475a31a;
    local_410[0x41f] = 0x403ee135;
    local_410[0x420] = 0x3f52fc26;
    local_410[0x421] = 0x40369a6f;
    local_410[0x422] = 1;
    local_410[0x45b] = 8;
    local_410[0x423] = 0;
    local_410[0x424] = 0xc0220000;
    local_410[0x425] = 0;
    local_410[0x426] = 0x403a0000;
    local_410[0x427] = 0;
    local_410[0x428] = 0xc0408000;
    local_410[0x429] = 0;
    local_410[0x42a] = 0x404a0000;
    local_410[0x42b] = 0;
    local_410[0x42c] = 0xc0100000;
    local_410[0x42d] = 0;
    local_410[0x42e] = 0xc0554000;
    local_410[0x42f] = 0;
    local_410[0x430] = 0xc01c0000;
    local_410[0x431] = 0;
    local_410[0x432] = 0x40390000;
    local_410[0x45c] = 0xa771c971;
    local_410[0x45d] = 0x40407474;
    local_410[0x45e] = 0xbc408d8f;
    local_410[0x45f] = 0x403957ae;
    local_410[0x460] = 1;
    local_410[0x499] = 8;
    local_410[0x461] = 0;
    local_410[0x462] = 0xc0240000;
    local_410[0x463] = 0;
    local_410[0x464] = 0x403c0000;
    local_410[0x465] = 0;
    local_410[0x466] = 0xc03d0000;
    local_410[0x467] = 0;
    local_410[0x468] = 0x40430000;
    local_410[0x469] = 0;
    local_410[0x46a] = 0;
    local_410[0x46b] = 0;
    local_410[0x46c] = 0xc0518000;
    local_410[0x46d] = 0;
    local_410[0x46e] = 0xc0140000;
    local_410[0x46f] = 0;
    local_410[0x470] = 0x40360000;
    local_410[0x49a] = 0x3cf2cf96;
    local_410[0x49b] = 0x403afbb8;
    local_410[0x49c] = 0xb94d9408;
    local_410[0x49d] = 0x40351bc2;
    local_410[0x49e] = 1;
    local_410[0x4d7] = 8;
    local_410[0x49f] = 0;
    local_410[0x4a0] = 0xc0080000;
    local_410[0x4a1] = 0;
    local_410[0x4a2] = 0x403b0000;
    local_410[0x4a3] = 0;
    local_410[0x4a4] = 0xc0418000;
    local_410[0x4a5] = 0;
    local_410[0x4a6] = 0x40460000;
    local_410[0x4a7] = 0;
    local_410[0x4a8] = 0xc0100000;
    local_410[0x4a9] = 0;
    local_410[0x4aa] = 0xc0524000;
    local_410[0x4ab] = 0;
    local_410[0x4ac] = 0xc01c0000;
    local_410[0x4ad] = 0;
    local_410[0x4ae] = 0x40370000;
    *local_3e8 = 0x75b81301;
    local_3e8[1] = 0x403b8f37;
    local_3e8[2] = 0x8d15047d;
    local_3e8[3] = 0x3f7e3169;
    local_3e8[4] = 0;
    local_3e8[5] = 0x3ff00000;
    local_3e8[6] = 0xba732df5;
    local_3e8[7] = 0x403c4e2c;
    local_3e8[8] = 0x9551358;
    local_3e8[9] = 0x3f7e1460;
    local_3e8[10] = 0;
    local_3e8[0xb] = 0x3ff00000;
    local_3e8[0xc] = 0x3b8e4b88;
    local_3e8[0xd] = 0x403baba5;
    local_3e8[0xe] = 0x62648a54;
    local_3e8[0xf] = 0x3f7dabcf;
    local_3e8[0x10] = 0;
    local_3e8[0x11] = 0x3ff00000;
    local_3e8[0x12] = 0x78811b1e;
    local_3e8[0x13] = 0x403c975d;
    local_3e8[0x14] = 0x2efb4028;
    local_3e8[0x15] = 0x3f7b76f8;
    local_3e8[0x16] = 0;
    local_3e8[0x17] = 0x3ff00000;
    local_3e8[0x18] = 0xf1fddebe;
    local_3e8[0x19] = 0x403ddd5e;
    local_3e8[0x1a] = 0xc99d6d64;
    local_3e8[0x1b] = 0x3f7d0748;
    local_3e8[0x1c] = 0;
    local_3e8[0x1d] = 0x3ff00000;
    local_3e8[0x1e] = 0x8d8ec95c;
    local_3e8[0x1f] = 0x403b4440;
    local_3e8[0x20] = 0x3e769976;
    local_3e8[0x21] = 0x3f7f76f7;
    local_3e8[0x22] = 0;
    local_3e8[0x23] = 0x3ff00000;
    local_3e8[0x24] = 0x84230fd0;
    local_3e8[0x25] = 0x403b7347;
    local_3e8[0x26] = 0x31e4a98d;
    local_3e8[0x27] = 0x3f7b403d;
    local_3e8[0x28] = 0;
    local_3e8[0x29] = 0x3ff00000;
    local_3e8[0x2a] = 0xdd1a21ea;
    local_3e8[0x2b] = 0x40400041;
    local_3e8[0x2c] = 0x417c997b;
    local_3e8[0x2d] = 0x3f7ea578;
    local_3e8[0x2e] = 0;
    local_3e8[0x2f] = 0x3ff00000;
    local_3e8[0x30] = 0xdd1a21ea;
    local_3e8[0x31] = 0x403b3441;
    local_3e8[0x32] = 0xfab0be57;
    local_3e8[0x33] = 0x3f7e8bf8;
    local_3e8[0x34] = 0;
    local_3e8[0x35] = 0x3ff00000;
    local_3e8[0x36] = 0xc7e28241;
    local_3e8[0x37] = 0x403b1398;
    local_3e8[0x38] = 0x562b6bfb;
    local_3e8[0x39] = 0x3f7e0a0a;
    local_3e8[0x3a] = 0;
    local_3e8[0x3b] = 0x3ff00000;
    local_3e8[0x3c] = 0x9c38b04b;
    local_3e8[0x3d] = 0x403bb5f9;
    local_3e8[0x3e] = 0x4c3b4a8c;
    local_3e8[0x3f] = 0x3f7d9133;
    local_3e8[0x40] = 0;
    local_3e8[0x41] = 0x3ff00000;
    local_3e8[0x42] = 0x746887a9;
    local_3e8[0x43] = 0x403d5107;
    local_3e8[0x44] = 0xc4949169;
    local_3e8[0x45] = 0x3f7d9df7;
    local_3e8[0x46] = 0;
    local_3e8[0x47] = 0x3ff00000;
    local_3e8[0x48] = 0x352a8438;
    local_3e8[0x49] = 0x403cf07b;
    local_3e8[0x4a] = 0x21ac3360;
    local_3e8[0x4b] = 0x3f7b0ff2;
    local_3e8[0x4c] = 0;
    local_3e8[0x4d] = 0x3ff00000;
    local_3e8[0x4e] = 0xe410b631;
    local_3e8[0x4f] = 0x404080a0;
    local_3e8[0x50] = 0xde8e1dee;
    local_3e8[0x51] = 0x3f7af40b;
    local_3e8[0x52] = 0;
    local_3e8[0x53] = 0x3ff00000;
    local_3e8[0x54] = 0x3aa79bbb;
    local_3e8[0x55] = 0x403e46e4;
    local_3e8[0x56] = 0x86405ca3;
    local_3e8[0x57] = 0x3f7dd693;
    local_3e8[0x58] = 0;
    local_3e8[0x59] = 0x3ff00000;
    local_3e8[0x5a] = 0x1da7b0b4;
    local_3e8[0x5b] = 0x403adafe;
    local_3e8[0x5c] = 0x7c1a130d;
    local_3e8[0x5d] = 0x3f7b94f2;
    local_3e8[0x5e] = 0;
    local_3e8[0x5f] = 0x3ff00000;
    local_3e8[0x60] = 0x3d31b9b6;
    local_3e8[0x61] = 0x403d9161;
    local_3e8[0x62] = 0xf78daf6f;
    local_3e8[99] = 0x3f7c8631;
    local_3e8[100] = 0;
    local_3e8[0x65] = 0x3ff00000;
    local_3e8[0x66] = 0x5475a31a;
    local_3e8[0x67] = 0x403ee135;
    local_3e8[0x68] = 0xc4ba8d38;
    local_3e8[0x69] = 0x3f79ebfb;
    local_3e8[0x6a] = 0;
    local_3e8[0x6b] = 0x3ff00000;
    local_3e8[0x6c] = 0xa771c971;
    local_3e8[0x6d] = 0x40407474;
    local_3e8[0x6e] = 0xdd0b449;
    local_3e8[0x6f] = 0x3f7f59ce;
    local_3e8[0x70] = 0;
    local_3e8[0x71] = 0x3ff00000;
    local_3e8[0x72] = 0x3cf2cf96;
    local_3e8[0x73] = 0x403afbb8;
    local_3e8[0x74] = 0x29b1182a;
    local_3e8[0x75] = 0x3f7d2239;
    local_3e8[0x76] = 0;
    local_3e8[0x77] = 0x3ff00000;
    local_51c = 0x1f5be5da;
    local_518 = 0xc0001bd6;
    local_514 = 0x3d70a3d7;
    uStack_510 = 0x403b870a;
    local_50c = 1;
    local_504 = 0x40428000;
    local_4fc = 0x40100000;
    local_4f4 = 0x40310000;
    local_4ec = 0x40320000;
    local_4e4 = 0x40478000;
    local_4dc = 0x401c0000;
    local_4d4 = 0x40400000;
    local_4cc = 0x40410000;
    local_4c4 = 0xc02e0000;
    local_4bc = 0x40080000;
    local_4b4 = 0xc0360000;
    local_4ac = 0x403d0000;
    local_4a4 = 0xc0370000;
    local_49c = 0x402c0000;
    local_494 = 0x40180000;
    local_48c = 0xc0220000;
    local_484 = 0xc0180000;
    local_47c = 0xbff00000;
    local_474 = 0x3ff00000;
    local_46c = 0x40100000;
    local_40c = 0x1f5be5da;
    local_408 = 0xc0001bd6;
    local_404 = 0x36c665aa;
    uStack_400 = 0x3f872204;
  }
LAB_08054c3c:
  local_3f8 = 0x3ff00000;
  local_3fc = 0;
  local_428 = 0x14;
  local_470 = 0;
  local_478 = 0;
  local_480 = 0;
  local_488 = 0;
  local_490 = 0;
  local_498 = 0;
  local_4a0 = 0;
  local_4a8 = 0;
  local_4b0 = 0;
  local_4b8 = 0;
  local_4c0 = 0;
  local_4c8 = 0;
  local_4d0 = 0;
  local_4d8 = 0;
  local_4e0 = 0;
  local_4e8 = 0;
  local_4f0 = 0;
  local_4f8 = 0;
  local_500 = 0;
  local_508 = 0;
  for (local_520 = 0; local_520 < 8; local_520 = local_520 + 1) {
    FUN_0804c7e8(param_1,local_520,local_3e0,local_3e4 + local_520 * 6,local_10c);
  }
  for (local_520 = 0; local_520 < 0x14; local_520 = local_520 + 1) {
    FUN_0804ca18(local_10c,local_410 + local_520 * 0x3e,local_1fc,local_520,local_3e0);
  }
  local_118 = 0x14;
  for (local_520 = 0; local_520 < 0x14; local_520 = local_520 + 1) {
    FUN_0804c7e8(local_1fc,local_520,local_3e0,local_3e8 + local_520 * 6,local_10c);
  }
  FUN_0804ca18(local_10c,&local_51c,local_2ec,0,local_3e0);
  FUN_0804c900(local_2ec,0,local_3e0,&local_40c,local_3dc);
  free(local_10);
  free(local_3e4);
  free(local_3e8);
  free(local_410);
  *param_2 = -(double)CONCAT44(uStack_510,local_514) * (double)CONCAT44(uStack_400,local_404);
  *param_3 = (double)CONCAT44(uStack_510,local_514) * (double)CONCAT44(uStack_400,local_404);
  return (longdouble)local_3dc[0];
}


/* ==== FUN_08054e44 @ 08054e44 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longdouble FUN_08054e44(undefined4 param_1,undefined4 param_2,int param_3)

{
  int local_670;
  undefined8 local_66c;
  undefined4 local_664;
  undefined4 local_660;
  undefined4 local_65c;
  undefined4 local_658;
  undefined4 local_654;
  undefined4 local_650;
  undefined4 local_64c;
  undefined4 local_648;
  undefined4 local_644;
  undefined4 local_640;
  undefined4 local_63c;
  undefined4 local_638;
  undefined4 local_634;
  undefined4 local_630;
  undefined4 local_62c;
  undefined4 local_628;
  undefined4 local_624;
  undefined4 local_620;
  undefined4 local_61c;
  undefined4 local_618;
  undefined4 local_614;
  undefined4 local_610;
  undefined4 local_60c;
  undefined4 local_608;
  undefined4 local_604;
  undefined4 local_600;
  undefined4 local_5fc;
  undefined4 local_5f8;
  undefined4 local_5f4;
  undefined4 local_5f0;
  undefined4 local_5ec;
  undefined4 local_5e8;
  undefined4 local_5e4;
  undefined4 local_5e0;
  undefined4 local_5dc;
  undefined4 local_5d8;
  undefined4 local_5d4;
  undefined4 local_5d0;
  undefined4 local_5cc;
  undefined4 local_5c8;
  undefined4 local_5c4;
  undefined4 local_5c0;
  undefined4 local_5bc;
  undefined4 local_5b8;
  undefined4 local_5b4;
  undefined4 local_5b0;
  undefined4 local_5ac;
  undefined4 local_5a8;
  undefined4 local_5a4;
  undefined4 local_5a0;
  undefined4 local_59c;
  undefined4 local_598;
  undefined4 local_594;
  undefined4 local_590;
  undefined4 local_58c;
  undefined4 local_588;
  undefined4 local_584;
  undefined4 local_580;
  undefined4 local_57c;
  undefined4 local_578;
  undefined4 local_574;
  undefined4 local_570;
  undefined4 local_56c;
  undefined4 local_568;
  undefined4 local_564;
  undefined4 local_560;
  undefined4 local_55c;
  undefined4 local_558;
  undefined4 local_554;
  undefined4 local_550;
  undefined4 local_54c;
  undefined4 local_548;
  undefined4 local_544;
  undefined4 local_540;
  undefined4 local_53c;
  undefined4 local_538;
  undefined4 local_534;
  undefined4 local_530;
  undefined4 local_52c;
  undefined4 local_528;
  undefined4 local_524;
  undefined4 local_520;
  undefined4 local_51c;
  undefined4 local_518;
  undefined4 local_514;
  undefined4 local_510;
  undefined4 local_50c;
  undefined4 local_508;
  undefined4 local_504;
  undefined4 local_500;
  undefined4 local_4fc;
  undefined4 local_4f8;
  undefined4 local_4f4;
  undefined4 local_4f0;
  undefined4 local_4ec;
  undefined4 local_4e8;
  undefined4 local_4e4;
  undefined4 local_4e0;
  undefined4 local_4dc;
  undefined4 local_4d8;
  undefined4 local_4d4;
  undefined4 local_4d0;
  undefined4 local_4cc;
  undefined4 local_4c8;
  undefined4 local_4c4;
  undefined4 local_4c0;
  undefined4 local_4bc;
  undefined4 local_4b8;
  undefined4 local_4b4;
  undefined4 local_4b0;
  undefined4 local_4ac;
  undefined4 local_4a8;
  undefined4 local_4a4;
  undefined4 local_4a0;
  undefined4 local_49c;
  undefined4 local_498;
  undefined4 local_494;
  undefined4 local_490;
  undefined4 local_48c;
  undefined4 local_488;
  undefined4 local_484;
  undefined4 local_480;
  undefined4 local_47c;
  undefined4 local_478;
  undefined4 local_474;
  undefined4 local_470;
  undefined4 local_46c;
  undefined4 local_468;
  undefined4 local_464;
  undefined4 local_460;
  undefined4 local_45c;
  undefined4 local_458;
  undefined4 local_454;
  undefined4 local_450;
  undefined4 local_44c;
  undefined4 local_448;
  undefined4 local_444;
  undefined4 local_440;
  undefined4 local_43c;
  undefined4 local_438;
  undefined4 local_434;
  undefined4 local_430;
  undefined4 local_42c;
  undefined4 local_428;
  undefined4 local_424;
  undefined4 local_420;
  undefined4 local_41c;
  undefined4 local_418;
  undefined4 local_414;
  undefined4 local_410;
  undefined4 local_40c;
  undefined4 local_408;
  undefined4 local_404;
  undefined4 local_400;
  undefined4 local_3fc;
  undefined4 local_3f8;
  undefined4 local_3f4;
  undefined4 local_3f0;
  undefined4 local_3ec;
  undefined4 local_3e8;
  undefined4 local_3e4;
  undefined4 local_3e0;
  undefined4 local_3dc;
  undefined4 local_3d8;
  undefined4 local_3d4;
  undefined4 local_3d0;
  undefined4 local_3cc;
  undefined4 local_3c8;
  undefined4 local_3c4;
  undefined4 local_3c0;
  undefined4 local_3bc;
  undefined4 local_3b8;
  undefined4 local_3b4;
  undefined4 local_3b0;
  undefined4 local_3ac;
  undefined4 local_3a8;
  undefined4 local_3a4;
  undefined4 local_3a0;
  undefined4 local_39c;
  undefined4 local_398;
  undefined4 local_394;
  undefined4 local_390;
  undefined4 local_38c;
  undefined4 local_388;
  undefined4 local_384;
  undefined4 local_380;
  undefined4 local_37c;
  undefined4 local_378;
  undefined4 local_374;
  undefined4 local_370;
  undefined4 local_36c;
  undefined4 local_368;
  undefined4 local_364;
  undefined4 local_360;
  undefined4 local_35c;
  undefined4 local_358;
  undefined4 local_354;
  undefined4 local_350;
  undefined4 local_34c;
  undefined4 local_348;
  undefined4 local_344;
  undefined4 local_340;
  undefined4 local_33c;
  undefined4 local_338;
  undefined4 local_334;
  undefined4 local_330;
  undefined4 local_32c;
  undefined4 local_328;
  undefined4 local_324;
  undefined4 local_320;
  undefined4 local_31c;
  undefined4 local_318;
  undefined4 local_314;
  undefined4 local_310;
  undefined4 local_30c;
  undefined4 local_308;
  undefined4 local_304;
  undefined4 local_300;
  undefined4 local_2fc;
  undefined4 local_2f8;
  undefined4 local_2f4;
  undefined4 local_2f0;
  undefined4 local_2ec;
  undefined4 local_2e8;
  undefined4 local_2e4;
  undefined4 local_2e0;
  undefined4 local_2dc;
  undefined4 local_2d8;
  undefined4 local_2d4;
  undefined4 local_2d0;
  undefined4 local_2cc;
  undefined4 local_2c8;
  undefined4 local_2c4;
  undefined4 local_2c0;
  undefined4 local_2bc;
  undefined4 local_2b8;
  undefined4 local_2b4;
  undefined4 local_2b0;
  undefined4 local_2ac;
  undefined4 local_2a8;
  undefined4 local_2a4;
  undefined4 local_2a0;
  undefined4 local_29c;
  undefined4 local_298;
  undefined4 local_294;
  undefined4 local_290;
  undefined4 local_28c;
  undefined4 local_288;
  undefined4 local_284;
  undefined4 local_280;
  undefined4 local_27c;
  undefined4 local_278;
  undefined4 local_274;
  undefined4 local_270;
  undefined4 local_26c;
  undefined4 local_268;
  undefined4 local_264;
  undefined4 local_260;
  undefined4 local_25c;
  undefined4 local_258;
  undefined4 local_254;
  undefined4 local_250;
  undefined4 local_24c;
  undefined4 local_248;
  undefined4 local_244;
  undefined4 local_240;
  undefined4 local_23c;
  undefined4 local_238;
  undefined4 local_234;
  undefined4 local_230;
  undefined4 local_22c;
  undefined4 local_228;
  undefined4 local_224;
  undefined4 local_220;
  undefined4 local_21c;
  undefined4 local_218;
  undefined4 local_214;
  undefined4 local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 local_204;
  undefined4 local_200;
  undefined4 local_1fc;
  undefined4 local_1f8;
  undefined4 local_1f4;
  undefined4 local_1f0;
  undefined4 local_1ec;
  undefined4 local_1e8;
  undefined4 local_1e4;
  undefined4 local_1e0;
  undefined4 local_1dc;
  undefined4 local_1d8;
  undefined4 local_1d4;
  undefined4 local_1d0;
  undefined4 local_1cc;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined4 local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b4;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  undefined4 local_180;
  undefined4 local_17c;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  
  if (param_3 == 1) {
    local_66c._0_4_ = 0xe1deacc9;
    local_66c._4_4_ = 0x3fd06876;
    local_664 = 0xe1deacc9;
    local_660 = 0x3fd06876;
    local_65c = 0x29307af2;
    local_658 = 0x3fc93e3e;
    local_654 = 0xf21f6cad;
    local_650 = 0x3fc1ab96;
    local_64c = 0x6b7aa26;
    local_648 = 0x3fce4ab6;
    local_644 = 0x4aada33c;
    local_640 = 0x3fd7fb22;
    local_63c = 0x39713ad6;
    local_638 = 0x3fda815e;
    local_634 = 0x6c2acb86;
    local_630 = 0x3fd6b806;
    local_62c = 0xc061847f;
    local_628 = 0x3fd1ab92;
    local_624 = 0xe6362a5e;
    local_620 = 0x3fcbc475;
    local_61c = 0xaf251c19;
    local_618 = 0x3fd431ce;
    local_614 = 0xd12018a4;
    local_610 = 0x3fe10a04;
    local_60c = 0xa704bc27;
    local_608 = 0x3fe3903e;
    local_604 = 0xc061847f;
    local_600 = 0x3fe1ab92;
    local_5fc = 0xd12018a4;
    local_5f8 = 0x3fe10a04;
    local_5f4 = 0xc061847f;
    local_5f0 = 0x3fe1ab92;
    local_5ec = 0xe1deacc9;
    local_5e8 = 0x3fe06876;
    local_5e4 = 0xc061847f;
    local_5e0 = 0x3fe1ab92;
    local_5dc = 0x858793de;
    local_5d8 = 0x3fe4d35a;
    local_5d4 = 0x52ce032e;
    local_5d0 = 0x3fe89cb2;
    local_5cc = 0xdd1a21ea;
    local_5c8 = 0x3feeec41;
    local_5c4 = 0xcc5b8dc5;
    local_5c0 = 0x3fef8dcf;
    local_5bc = 0xedd8b60f;
    local_5b8 = 0x3fee4ab3;
    local_5b4 = 0xdd1a21ea;
    local_5b0 = 0x3feeec41;
    local_5ac = 0xfd3b29a;
    local_5a8 = 0x3feb22ea;
    local_5a4 = 0xedd8b60f;
    local_5a0 = 0x3fee4ab3;
    local_59c = 0x7136a401;
    local_598 = 0x3ff33f72;
    local_594 = 0xafa2f05a;
    local_590 = 0x3ff24d20;
    local_58c = 0x9b52007e;
    local_588 = 0x3ff0b938;
    local_584 = 0xee0f3cb4;
    local_580 = 0x3ff15ace;
    local_57c = 0xd8c2a455;
    local_578 = 0x3ff39042;
    local_574 = 0x5bea0ba2;
    local_570 = 0x3ff574e6;
    local_56c = 0xafa2f05a;
    local_568 = 0x3ff24d20;
    local_564 = 0xe5b8561d;
    local_560 = 0x3feda923;
    local_55c = 0xb020c49c;
    local_558 = 0x3ff06872;
    local_554 = 0x9a5657fb;
    local_550 = 0x3ff48294;
    local_54c = 0x469d7343;
    local_548 = 0x3ff7aa5a;
    local_544 = 0x5bea0ba2;
    local_540 = 0x3ff574e6;
    local_53c = 0x9b52007e;
    local_538 = 0x3ff0b938;
    local_534 = 0xb020c49c;
    local_530 = 0x3ff06872;
    local_52c = 0xc471b478;
    local_528 = 0x3ff1fc5a;
    local_524 = 0xd9407896;
    local_520 = 0x3ff1ab94;
    local_51c = 0xd9407896;
    local_518 = 0x3ff1ab94;
    local_514 = 0x471b4784;
    local_510 = 0x3ff5c5ac;
    local_50c = 0xdd97f62b;
    local_508 = 0x3ffd0793;
    local_504 = 0xf1e8e608;
    local_500 = 0x3ffe9b7b;
    local_4fc = 0x3150dae4;
    local_4f8 = 0x3ff9dfce;
    local_4f4 = 0x5bea0ba2;
    local_4f0 = 0x3ff574e6;
    local_4ec = 0xc3f3e037;
    local_4e8 = 0x3ff3e108;
    local_4e4 = 0x6fbd273d;
    local_4e0 = 0x3ff8ed7c;
    local_4dc = 0x30d306a3;
    local_4d8 = 0x3ffbc47c;
    local_4d4 = 0x471b4784;
    local_4d0 = 0x3ff5c5ac;
    local_4cc = 0x471b4784;
    local_4c8 = 0x3ff5c5ac;
    local_4c4 = 0xf266ba49;
    local_4c0 = 0x3ffcb6cd;
    local_4bc = 0xf266ba49;
    local_4b8 = 0x3ffcb6cd;
    local_4b4 = 0x3150dae4;
    local_4b0 = 0x3ff9dfce;
    local_4ac = 0x7b352a8;
    local_4a8 = 0x3ffa815a;
    local_4a4 = 0x7b352a8;
    local_4a0 = 0x3ffa815a;
    local_49c = 0x7b352a8;
    local_498 = 0x3ffa815a;
    local_494 = 0x30d306a3;
    local_490 = 0x3ffbc47c;
    local_48c = 0x3150dae4;
    local_488 = 0x3ff9dfce;
    local_484 = 0x5bea0ba2;
    local_480 = 0x3ff574e6;
    local_47c = 0x7136a401;
    local_478 = 0x3ff33f72;
    local_474 = 0xc3f3e037;
    local_470 = 0x3ff3e108;
    local_46c = 0x703afb7f;
    local_468 = 0x3ff708ce;
    local_464 = 0x1cffeb07;
    local_460 = 0x3ff84be6;
    local_45c = 0xaea747d8;
    local_458 = 0x3ff6167c;
    local_454 = 0x848beb5b;
    local_450 = 0x3ff89cb6;
    local_44c = 0xc4ef88b9;
    local_448 = 0x400017ac;
    local_444 = 0xf1e8e608;
    local_440 = 0x3ffe9b7b;
    local_43c = 0x9a5657fb;
    local_438 = 0x3ff48294;
    local_434 = 0xc471b478;
    local_430 = 0x3ff1fc5a;
    local_42c = 0xd8c2a455;
    local_428 = 0x3ff39042;
    local_424 = 0xafa2f05a;
    local_420 = 0x3ff24d20;
    local_41c = 0xd9407896;
    local_418 = 0x3ff1ab94;
    local_414 = 0xee0f3cb4;
    local_410 = 0x3ff15ace;
    local_40c = 0xd9407896;
    local_408 = 0x3ff1ab94;
    local_404 = 0x9b52007e;
    local_400 = 0x3ff0b938;
    local_3fc = 0xedd8b60f;
    local_3f8 = 0x3fee4ab3;
    local_3f4 = 0xf676ea42;
    local_3f0 = 0x3fed0795;
    local_3ec = 0x6c2acb86;
    local_3e8 = 0x3fe6b806;
    local_3e4 = 0x7ce95fab;
    local_3e0 = 0x3fe61678;
    local_3dc = 0xedd8b60f;
    local_3d8 = 0x3fee4ab3;
    local_3d4 = 0xedd8b60f;
    local_3d0 = 0x3fee4ab3;
    local_3cc = 0x17f4128c;
    local_3c8 = 0x3febc47a;
    local_3c4 = 0x7357e67;
    local_3c0 = 0x3fec6608;
    local_3bc = 0x17f4128c;
    local_3b8 = 0x3febc47a;
    local_3b4 = 0x17f4128c;
    local_3b0 = 0x3febc47a;
    local_3ac = 0x5b6c3761;
    local_3a8 = 0x3fe75994;
    local_3a4 = 0xd12018a4;
    local_3a0 = 0x3fe10a04;
    local_39c = 0xd4f9c1f8;
    local_398 = 0x3fde4ab1;
    local_394 = 0x39713ad6;
    local_390 = 0x3fda815e;
    local_38c = 0x9ee45c36;
    local_388 = 0x3fd2eeae;
    local_384 = 0xc061847f;
    local_380 = 0x3fd1ab92;
    local_37c = 0x9ee45c36;
    local_378 = 0x3fd2eeae;
    local_374 = 0xe1deacc9;
    local_370 = 0x3fd06876;
    local_36c = 0xc061847f;
    local_368 = 0x3fd1ab92;
    local_364 = 0x6c2acb86;
    local_360 = 0x3fd6b806;
    local_35c = 0x39713ad6;
    local_358 = 0x3fda815e;
    local_354 = 0x39713ad6;
    local_350 = 0x3fda815e;
    local_34c = 0x9ee45c36;
    local_348 = 0x3fd2eeae;
    local_344 = 0xf21f6cad;
    local_340 = 0x3fc1ab96;
    local_33c = 0x1a5f26d;
    local_338 = 0x3fb431cd;
    local_334 = 0xa33bd9cb;
    local_330 = 0x3fbe4aad;
    local_32c = 0xf21f6cad;
    local_328 = 0x3fc1ab96;
    local_324 = 0xd6afa49e;
    local_320 = 0x3fb93e3f;
    local_31c = 0x1a5f26d;
    local_318 = 0x3fb431cd;
    local_314 = 0x1a5f26d;
    local_310 = 0x3fb431cd;
    local_30c = 0xf21f6cad;
    local_308 = 0x3fc1ab96;
    local_304 = 0xaf251c19;
    local_300 = 0x3fc431ce;
    local_2fc = 0x5938807a;
    local_2f8 = 0x3fae4ab4;
    local_2f4 = 0;
    local_2f0 = 0;
    local_2ec = 0;
    local_2e8 = 0;
    local_2e4 = 0;
    local_2e0 = 0;
    local_2dc = 0;
    local_2d8 = 0;
    local_2d4 = 0;
    local_2d0 = 0;
    local_2cc = 0;
    local_2c8 = 0;
    local_2c4 = 0;
    local_2c0 = 0;
    local_2bc = 0;
    local_2b8 = 0;
    local_2b4 = 0;
    local_2b0 = 0;
    local_2ac = 0;
    local_2a8 = 0;
    local_2a4 = 0;
    local_2a0 = 0;
    local_29c = 0;
    local_298 = 0;
    local_294 = 0;
    local_290 = 0;
    local_28c = 0;
    local_288 = 0;
    local_284 = 0;
    local_280 = 0;
    local_27c = 0;
    local_278 = 0;
    local_274 = 0;
    local_270 = 0;
    local_26c = 0;
    local_268 = 0;
    local_264 = 0;
    local_260 = 0;
    local_25c = 0;
    local_258 = 0;
    local_254 = 0;
    local_250 = 0;
    local_24c = 0;
    local_248 = 0;
    local_244 = 0;
    local_240 = 0;
    local_23c = 0;
    local_238 = 0;
    local_234 = 0;
    local_230 = 0;
    local_22c = 0;
    local_228 = 0;
    local_224 = 0;
    local_220 = 0;
    local_21c = 0;
    local_218 = 0;
    local_214 = 0;
    local_210 = 0;
    local_20c = 0;
    local_208 = 0;
    local_204 = 0;
    local_200 = 0;
    local_1fc = 0;
    local_1f8 = 0;
    local_1f4 = 0;
    local_1f0 = 0;
    local_1ec = 0;
    local_1e8 = 0;
    local_1e4 = 0;
    local_1e0 = 0;
    local_1dc = 0;
    local_1d8 = 0;
    local_1d4 = 0;
    local_1d0 = 0;
    local_1cc = 0;
    local_1c8 = 0;
    local_1c4 = 0;
    local_1c0 = 0;
    local_1bc = 0;
    local_1b8 = 0;
    local_1b4 = 0;
    local_1b0 = 0;
    local_1ac = 0;
    local_1a8 = 0;
    local_1a4 = 0;
    local_1a0 = 0;
    local_19c = 0;
    local_198 = 0;
    local_194 = 0;
    local_190 = 0;
    local_18c = 0;
    local_188 = 0;
    local_184 = 0;
    local_180 = 0;
    local_17c = 0;
    local_178 = 0;
    local_174 = 0;
    local_170 = 0;
    local_16c = 0;
    local_168 = 0;
    local_164 = 0;
    local_160 = 0;
    local_15c = 0;
    local_158 = 0;
    local_154 = 0;
    local_150 = 0;
    local_14c = 0;
    local_148 = 0;
    local_144 = 0;
    local_140 = 0;
    local_13c = 0;
    local_138 = 0;
    local_134 = 0;
    local_130 = 0;
    local_12c = 0;
    local_128 = 0;
    local_124 = 0;
    local_120 = 0;
    local_11c = 0;
    local_118 = 0;
    local_114 = 0;
    local_110 = 0;
    local_10c = 0;
    local_108 = 0;
    local_104 = 0;
    local_100 = 0;
    local_fc = 0;
    local_f8 = 0;
    local_f4 = 0;
    local_f0 = 0;
    local_ec = 0;
    local_e8 = 0;
    local_e4 = 0;
    local_e0 = 0;
    local_dc = 0;
    local_d8 = 0;
    local_d4 = 0;
    local_d0 = 0;
    local_cc = 0;
    local_c8 = 0;
    local_c4 = 0;
    local_c0 = 0;
    local_bc = 0;
    local_b8 = 0;
    local_b4 = 0;
    local_b0 = 0;
    local_ac = 0;
    local_a8 = 0;
    local_a4 = 0;
    local_a0 = 0;
    local_9c = 0;
    local_98 = 0;
    local_94 = 0;
    local_90 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    local_80 = 0;
    local_7c = 0;
    local_78 = 0;
    local_74 = 0;
    local_70 = 0;
    local_6c = 0;
    local_68 = 0;
    local_64 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    local_54 = 0;
    local_50 = 0;
    local_4c = 0;
    local_48 = 0;
    local_44 = 0;
    local_40 = 0;
    local_3c = 0;
    local_38 = 0;
    local_34 = 0;
    local_30 = 0;
  }
  else {
    if (param_3 < 2) {
      if (param_3 == 0) {
        local_66c._0_4_ = 0xda8bd231;
        local_66c._4_4_ = 0x3fd62afd;
        local_664 = 0xda8bd231;
        local_660 = 0x3fd62afd;
        local_65c = 0x4473cd57;
        local_658 = 0x3fcf4bbe;
        local_654 = 0xf737da62;
        local_650 = 0x3fd38f57;
        local_64c = 0xe8e1d649;
        local_648 = 0x3fd4dd2a;
        local_644 = 0x13e3e293;
        local_640 = 0x3fd0f3b2;
        local_63c = 0xda8bd231;
        local_638 = 0x3fd62afd;
        local_634 = 0x611fd588;
        local_630 = 0x3fdcb018;
        local_62c = 0x6f75d9a1;
        local_628 = 0x3fdb6245;
        local_624 = 0xda8bd231;
        local_620 = 0x3fd62afd;
        local_61c = 0xf737da62;
        local_618 = 0x3fd38f57;
        local_614 = 0x52c9d170;
        local_610 = 0x3fddfdeb;
        local_60c = 0xf737da62;
        local_608 = 0x3fe38f57;
        local_604 = 0x13e3e293;
        local_600 = 0x3fe0f3b2;
        local_5fc = 0x4473cd57;
        local_5f8 = 0x3fdf4bbe;
        local_5f4 = 0x8cb8e087;
        local_5f0 = 0x3fe19a9b;
        local_5ec = 0x13e3e293;
        local_5e8 = 0x3fe0f3b2;
        local_5e4 = 0x52c9d170;
        local_5e0 = 0x3fddfdeb;
        local_5dc = 0x13e3e293;
        local_5d8 = 0x3fe0f3b2;
        local_5d4 = 0xb356da01;
        local_5d0 = 0x3fe778ce;
        local_5cc = 0x96aad1d0;
        local_5c8 = 0x3fea1474;
        local_5c4 = 0x61b6d43d;
        local_5c0 = 0x3fe58414;
        local_5bc = 0x9b0ee49f;
        local_5b8 = 0x3fe04cc8;
        local_5b4 = 0x9b0ee49f;
        local_5b0 = 0x3fe04cc8;
        local_5ac = 0xc1acde1a;
        local_5a8 = 0x3fe62afb;
        local_5a4 = 0x8854cdb8;
        local_5a0 = 0x3feb6247;
        local_59c = 0x96aad1d0;
        local_598 = 0x3fea1474;
        local_594 = 0xc1acde1a;
        local_590 = 0x3fe62afb;
        local_58c = 0xf737da62;
        local_588 = 0x3fe38f57;
        local_584 = 0xf737da62;
        local_580 = 0x3fe38f57;
        local_57c = 0xc1acde1a;
        local_578 = 0x3fe62afb;
        local_574 = 0x7e62dc6e;
        local_570 = 0x3fe2e86e;
        local_56c = 0x611fd588;
        local_568 = 0x3fdcb018;
        local_564 = 0x7e62dc6e;
        local_560 = 0x3fe2e86e;
        local_55c = 0xb356da01;
        local_558 = 0x3fe778ce;
        local_554 = 0xb356da01;
        local_550 = 0x3fe778ce;
        local_54c = 0x8854cdb8;
        local_548 = 0x3feb6247;
        local_544 = 0x45a1cac1;
        local_540 = 0x3ff0f3b6;
        local_53c = 0xc3dee782;
        local_538 = 0x3ff14725;
        local_534 = 0xbd48cb4b;
        local_530 = 0x3feff2a7;
        local_52c = 0x96aad1d0;
        local_528 = 0x3fea1474;
        local_524 = 0x700cd856;
        local_520 = 0x3fe43641;
        local_51c = 0xb356da01;
        local_518 = 0x3fe778ce;
        local_514 = 0xbd48cb4b;
        local_510 = 0x3feff2a7;
        local_50c = 0xa1cac083;
        local_508 = 0x3ff43645;
        local_504 = 0xa1cac083;
        local_500 = 0x3ff43645;
        local_4fc = 0xc3dee782;
        local_4f8 = 0x3ff14725;
        local_4f4 = 0x374bc6a8;
        local_4f0 = 0x3ff24189;
        local_4ec = 0x9374bc6a;
        local_4e8 = 0x3ff58418;
        local_4e4 = 0x11b1d92b;
        local_4e0 = 0x3ff5d788;
        local_4dc = 0xa1cac083;
        local_4d8 = 0x3ff43645;
        local_4d4 = 0x374bc6a8;
        local_4d0 = 0x3ff24189;
        local_4cc = 0xf2d3c793;
        local_4c8 = 0x3fed5703;
        local_4c4 = 0xcccccccd;
        local_4c0 = 0x3ff04ccc;
        local_4bc = 0x8c3f3e0;
        local_4b8 = 0x3ff6d1e1;
        local_4b4 = 0x11b1d92b;
        local_4b0 = 0x3ff5d788;
        local_4ac = 0x374bc6a8;
        local_4a8 = 0x3ff24189;
        local_4a4 = 0xb020c49c;
        local_4a0 = 0x3ff2e872;
        local_49c = 0xbd48cb4b;
        local_498 = 0x3feff2a7;
        local_494 = 0x79fec99f;
        local_490 = 0x3fecb01a;
        local_48c = 0xa1cac083;
        local_488 = 0x3ff43645;
        local_484 = 0x11b1d92b;
        local_480 = 0x3ff5d788;
        local_47c = 0x28f5c28f;
        local_478 = 0x3ff38f5c;
        local_474 = 0xc3dee782;
        local_470 = 0x3ff14725;
        local_46c = 0xa500d5e9;
        local_468 = 0x3fe8c6a1;
        local_464 = 0x3a81dc0e;
        local_460 = 0x3fe6d1e5;
        local_45c = 0x45a1cac1;
        local_458 = 0x3ff0f3b6;
        local_454 = 0x8feef5ed;
        local_450 = 0x3ff62af7;
        local_44c = 0x8a86d71f;
        local_448 = 0x3ff67e71;
        local_444 = 0xa732df50;
        local_440 = 0x3ff3e2cb;
        local_43c = 0xc3dee782;
        local_438 = 0x3ff14725;
        local_434 = 0xc3dee782;
        local_430 = 0x3ff14725;
        local_42c = 0x28f5c28f;
        local_428 = 0x3ff38f5c;
        local_424 = 0x9374bc6a;
        local_420 = 0x3ff58418;
        local_41c = 0x3cb3e575;
        local_418 = 0x3ff1ee0f;
        local_414 = 0x61b6d43d;
        local_410 = 0x3fe58414;
        local_40c = 0x61b6d43d;
        local_408 = 0x3fe58414;
        local_404 = 0x129cbab;
        local_400 = 0x3fec0931;
        local_3fc = 0xf2d3c793;
        local_3f8 = 0x3fed5703;
        local_3f4 = 0xbd48cb4b;
        local_3f0 = 0x3feff2a7;
        local_3ec = 0xcb9ecf64;
        local_3e8 = 0x3feea4d4;
        local_3e4 = 0x6ba8c587;
        local_3e0 = 0x3fedfded;
        local_3dc = 0xcccccccd;
        local_3d8 = 0x3ff04ccc;
        local_3d4 = 0x4473cd57;
        local_3d0 = 0x3fef4bbe;
        local_3cc = 0xbd48cb4b;
        local_3c8 = 0x3feff2a7;
        local_3c4 = 0xcb9ecf64;
        local_3c0 = 0x3feea4d4;
        local_3bc = 0x8854cdb8;
        local_3b8 = 0x3feb6247;
        local_3b4 = 0x4473cd57;
        local_3b0 = 0x3fef4bbe;
        local_3ac = 0xcccccccd;
        local_3a8 = 0x3ff04ccc;
        local_3a4 = 0xcb9ecf64;
        local_3a0 = 0x3feea4d4;
        local_39c = 0x6ba8c587;
        local_398 = 0x3fedfded;
        local_394 = 0x96aad1d0;
        local_390 = 0x3fea1474;
        local_38c = 0xf7fcfc4;
        local_388 = 0x3feabb5e;
        local_384 = 0x96aad1d0;
        local_380 = 0x3fea1474;
        local_37c = 0x700cd856;
        local_378 = 0x3fe43641;
        local_374 = 0xa500d5e9;
        local_370 = 0x3fe8c6a1;
        local_36c = 0x4473cd57;
        local_368 = 0x3fef4bbe;
        local_364 = 0xa500d5e9;
        local_360 = 0x3fe8c6a1;
        local_35c = 0x3a81dc0e;
        local_358 = 0x3fe6d1e5;
        local_354 = 0x129cbab;
        local_350 = 0x3fec0931;
        local_34c = 0x96aad1d0;
        local_348 = 0x3fea1474;
        local_344 = 0x3a81dc0e;
        local_340 = 0x3fe6d1e5;
        local_33c = 0xf737da62;
        local_338 = 0x3fe38f57;
        local_334 = 0xe8e1d649;
        local_330 = 0x3fe4dd2a;
        local_32c = 0x8854cdb8;
        local_328 = 0x3feb6247;
        local_324 = 0x2c2bd7f5;
        local_320 = 0x3fe81fb8;
        local_31c = 0x52c9d170;
        local_318 = 0x3fddfdeb;
        local_314 = 0x611fd588;
        local_310 = 0x3fdcb018;
        local_30c = 0x700cd856;
        local_308 = 0x3fe43641;
        local_304 = 0x1dd5d3dd;
        local_300 = 0x3fe96d8b;
        local_2fc = 0xa500d5e9;
        local_2f8 = 0x3fe8c6a1;
        local_2f4 = 0x58dde7a;
        local_2f0 = 0x3fe24185;
        local_2ec = 0x6f75d9a1;
        local_2e8 = 0x3fdb6245;
        local_2e4 = 0x7dcbddba;
        local_2e0 = 0x3fda1472;
        local_2dc = 0x7dcbddba;
        local_2d8 = 0x3fda1472;
        local_2d4 = 0x9b0ee49f;
        local_2d0 = 0x3fe04cc8;
        local_2cc = 0x13e3e293;
        local_2c8 = 0x3fe0f3b2;
        local_2c4 = 0xda8bd231;
        local_2c0 = 0x3fd62afd;
        local_2bc = 0x611fd588;
        local_2b8 = 0x3fccb018;
        local_2b4 = 0x13e3e293;
        local_2b0 = 0x3fd0f3b2;
        local_2ac = 0x7dcbddba;
        local_2a8 = 0x3fda1472;
        local_2a4 = 0x52c9d170;
        local_2a0 = 0x3fddfdeb;
        local_29c = 0x611fd588;
        local_298 = 0x3fdcb018;
        local_294 = 0x611fd588;
        local_290 = 0x3fdcb018;
        local_28c = 0xbddfca00;
        local_288 = 0x3fd8c6a3;
        local_284 = 0x13e3e293;
        local_280 = 0x3fd0f3b2;
        local_27c = 0x13e3e293;
        local_278 = 0x3fd0f3b2;
        local_274 = 0xda8bd231;
        local_270 = 0x3fd62afd;
        local_26c = 0x58dde7a;
        local_268 = 0x3fd24185;
        local_264 = 0x7dcbddba;
        local_260 = 0x3fca1472;
        local_25c = 0xb723ee1c;
        local_258 = 0x3fc4dd26;
        local_254 = 0xf1f2f703;
        local_250 = 0x3faf4bbf;
        local_24c = 0;
        local_248 = 0;
        local_244 = 0;
        local_240 = 0;
        local_23c = 0;
        local_238 = 0;
        local_234 = 0;
        local_230 = 0;
        local_22c = 0;
        local_228 = 0;
        local_224 = 0;
        local_220 = 0;
        local_21c = 0;
        local_218 = 0;
        local_214 = 0;
        local_210 = 0;
        local_20c = 0;
        local_208 = 0;
        local_204 = 0;
        local_200 = 0;
        local_1fc = 0;
        local_1f8 = 0;
        local_1f4 = 0;
        local_1f0 = 0;
        local_1ec = 0;
        local_1e8 = 0;
        local_1e4 = 0;
        local_1e0 = 0;
        local_1dc = 0;
        local_1d8 = 0;
        local_1d4 = 0;
        local_1d0 = 0;
        local_1cc = 0;
        local_1c8 = 0;
        local_1c4 = 0;
        local_1c0 = 0;
        local_1bc = 0;
        local_1b8 = 0;
        local_1b4 = 0;
        local_1b0 = 0;
        local_1ac = 0;
        local_1a8 = 0;
        local_1a4 = 0;
        local_1a0 = 0;
        local_19c = 0;
        local_198 = 0;
        local_194 = 0;
        local_190 = 0;
        local_18c = 0;
        local_188 = 0;
        local_184 = 0;
        local_180 = 0;
        local_17c = 0;
        local_178 = 0;
        local_174 = 0;
        local_170 = 0;
        local_16c = 0;
        local_168 = 0;
        local_164 = 0;
        local_160 = 0;
        local_15c = 0;
        local_158 = 0;
        local_154 = 0;
        local_150 = 0;
        local_14c = 0;
        local_148 = 0;
        local_144 = 0;
        local_140 = 0;
        local_13c = 0;
        local_138 = 0;
        local_134 = 0;
        local_130 = 0;
        local_12c = 0;
        local_128 = 0;
        local_124 = 0;
        local_120 = 0;
        local_11c = 0;
        local_118 = 0;
        local_114 = 0;
        local_110 = 0;
        local_10c = 0;
        local_108 = 0;
        local_104 = 0;
        local_100 = 0;
        local_fc = 0;
        local_f8 = 0;
        local_f4 = 0;
        local_f0 = 0;
        local_ec = 0;
        local_e8 = 0;
        local_e4 = 0;
        local_e0 = 0;
        local_dc = 0;
        local_d8 = 0;
        local_d4 = 0;
        local_d0 = 0;
        local_cc = 0;
        local_c8 = 0;
        local_c4 = 0;
        local_c0 = 0;
        local_bc = 0;
        local_b8 = 0;
        local_b4 = 0;
        local_b0 = 0;
        local_ac = 0;
        local_a8 = 0;
        local_a4 = 0;
        local_a0 = 0;
        local_9c = 0;
        local_98 = 0;
        local_94 = 0;
        local_90 = 0;
        local_8c = 0;
        local_88 = 0;
        local_84 = 0;
        local_80 = 0;
        local_7c = 0;
        local_78 = 0;
        local_74 = 0;
        local_70 = 0;
        local_6c = 0;
        local_68 = 0;
        local_64 = 0;
        local_60 = 0;
        local_5c = 0;
        local_58 = 0;
        local_54 = 0;
        local_50 = 0;
        local_4c = 0;
        local_48 = 0;
        local_44 = 0;
        local_40 = 0;
        local_3c = 0;
        local_38 = 0;
        local_34 = 0;
        local_30 = 0;
        goto LAB_08058c26;
      }
    }
    else if (param_3 == 2) {
      local_66c._0_4_ = 0x9e3864cb;
      local_66c._4_4_ = 0x3fce80cf;
      local_664 = 0x9e3864cb;
      local_660 = 0x3fbe80cf;
      local_65c = 0x9e3864cb;
      local_658 = 0x3fce80cf;
      local_654 = 0xe2b063e0;
      local_650 = 0x3fc96b54;
      local_64c = 0x272862f6;
      local_648 = 0x3fc455da;
      local_644 = 0x9e3864cb;
      local_640 = 0x3fbe80cf;
      local_63c = 0x9e3864cb;
      local_638 = 0x3fbe80cf;
      local_634 = 0x9e3864cb;
      local_630 = 0x3fce80cf;
      local_62c = 0xfb224aae;
      local_628 = 0x3fd1cb20;
      local_624 = 0x84ec636b;
      local_620 = 0x3fd6e097;
      local_61c = 0x58e64b23;
      local_618 = 0x3fd455de;
      local_614 = 0x9e3864cb;
      local_610 = 0x3fce80cf;
      local_60c = 0x9e3864cb;
      local_608 = 0x3fce80cf;
      local_604 = 0xe2b063e0;
      local_600 = 0x3fc96b54;
      local_5fc = 0x84ec636b;
      local_5f8 = 0x3fd6e097;
      local_5f4 = 0x40746456;
      local_5f0 = 0x3fdbf612;
      local_5ec = 0x9e3864cb;
      local_5e8 = 0x3fce80cf;
      local_5e4 = 0xe2b063e0;
      local_5e0 = 0x3fc96b54;
      local_5dc = 0xfb224aae;
      local_5d8 = 0x3fd1cb20;
      local_5d4 = 0x9e3864cb;
      local_5d0 = 0x3fce80cf;
      local_5cc = 0xfb224aae;
      local_5c8 = 0x3fd1cb20;
      local_5c4 = 0x651f3e8a;
      local_5c0 = 0x3fe085c4;
      local_5bc = 0x58e64b23;
      local_5b8 = 0x3fe455de;
      local_5b4 = 0xeee95747;
      local_5b0 = 0x3fe59b3a;
      local_5ac = 0x9dcb5782;
      local_5a8 = 0x3fe6e099;
      local_5a4 = 0xeee95747;
      local_5a0 = 0x3fe59b3a;
      local_59c = 0xd677707a;
      local_598 = 0x3fed3b6e;
      local_594 = 0x52934acb;
      local_590 = 0x3ff26dd0;
      local_58c = 0x7dfe32a0;
      local_588 = 0x3ff085c6;
      local_584 = 0x2795703f;
      local_580 = 0x3febf610;
      local_57c = 0xd677707a;
      local_578 = 0x3fed3b6e;
      local_574 = 0x6c7a7c9e;
      local_570 = 0x3fee80cb;
      local_56c = 0x1b5c7cd9;
      local_568 = 0x3fefc62a;
      local_564 = 0xe2435697;
      local_560 = 0x3ff1cb1e;
      local_55c = 0x6c0d6f54;
      local_558 = 0x3ff6e095;
      local_554 = 0x7c84b5e;
      local_550 = 0x3ff59b3d;
      local_54c = 0x1b5c7cd9;
      local_548 = 0x3fefc62a;
      local_544 = 0x272862f6;
      local_540 = 0x3ff455da;
      local_53c = 0x7c84b5e;
      local_538 = 0x3ff59b3d;
      local_534 = 0xe2435697;
      local_530 = 0x3ff1cb1e;
      local_52c = 0xee4e26d5;
      local_528 = 0x3ff12877;
      local_524 = 0xdc5d6388;
      local_520 = 0x3ff78346;
      local_51c = 0x6c0d6f54;
      local_518 = 0x3ff6e095;
      local_514 = 0xc2e33eff;
      local_510 = 0x3ff31081;
      local_50c = 0xdc5d6388;
      local_508 = 0x3ff78346;
      local_504 = 0x9192641b;
      local_500 = 0x3ffab0b3;
      local_4fc = 0x21426fe7;
      local_4f8 = 0x3ffa0e02;
      local_4f4 = 0x66277c46;
      local_4f0 = 0x3ffc98bd;
      local_4ec = 0xf5d78812;
      local_4e8 = 0x3ffbf60b;
      local_4e4 = 0x9192641b;
      local_4e0 = 0x3ffab0b3;
      local_4dc = 0xf5d78812;
      local_4d8 = 0x3ffbf60b;
      local_4d4 = 0x66277c46;
      local_4d0 = 0x3ffc98bd;
      local_4cc = 0xbcfd4bf1;
      local_4c8 = 0x3ff8c8a9;
      local_4c4 = 0x33333333;
      local_4c0 = 0x3ff3b333;
      local_4bc = 0xf5d78812;
      local_4b8 = 0x3ffbf60b;
      local_4b4 = 0xc5d63886;
      local_4b0 = 0x4000346d;
      local_4ac = 0x1b5c7cd9;
      local_4a8 = 0x3fffc62a;
      local_4a4 = 0x3abc9470;
      local_4a0 = 0x3ffe80c7;
      local_49c = 0x1e2584f;
      local_498 = 0x3ffb5365;
      local_494 = 0xc5d63886;
      local_490 = 0x4000346d;
      local_48c = 0xc5d63886;
      local_488 = 0x4000346d;
      local_484 = 0x1e2584f;
      local_480 = 0x3ffb5365;
      local_47c = 0x6c0d6f54;
      local_478 = 0x3ff6e095;
      local_474 = 0x78183f92;
      local_470 = 0x3ff63dee;
      local_46c = 0x4cad57bc;
      local_468 = 0x3ff825f8;
      local_464 = 0x21426fe7;
      local_460 = 0x3ffa0e02;
      local_45c = 0x1e2584f;
      local_458 = 0x3ffb5365;
      local_454 = 0xdc5d6388;
      local_450 = 0x3ff78346;
      local_44c = 0x9778572a;
      local_448 = 0x3ff4f88b;
      local_444 = 0xe2435697;
      local_440 = 0x3ff1cb1e;
      local_43c = 0x7dfe32a0;
      local_438 = 0x3ff085c6;
      local_434 = 0x52934acb;
      local_430 = 0x3ff26dd0;
      local_42c = 0x33333333;
      local_428 = 0x3ff3b333;
      local_424 = 0x4cad57bc;
      local_420 = 0x3ff825f8;
      local_41c = 0x7c84b5e;
      local_418 = 0x3ff59b3d;
      local_414 = 0x1b5c7cd9;
      local_410 = 0x3fefc62a;
      local_40c = 0x1b5c7cd9;
      local_408 = 0x3fefc62a;
      local_404 = 0xe2435697;
      local_400 = 0x3ff1cb1e;
      local_3fc = 0x7dfe32a0;
      local_3f8 = 0x3ff085c6;
      local_3f4 = 0x9dcb5782;
      local_3f0 = 0x3fe6e099;
      local_3ec = 0xeee95747;
      local_3e8 = 0x3fe59b3a;
      local_3e4 = 0xe2b063e0;
      local_3e0 = 0x3fe96b54;
      local_3dc = 0x78b37004;
      local_3d8 = 0x3feab0b1;
      local_3d4 = 0x2795703f;
      local_3d0 = 0x3febf610;
      local_3cc = 0x1b5c7cd9;
      local_3c8 = 0x3fefc62a;
      local_3c4 = 0x7dfe32a0;
      local_3c0 = 0x3ff085c6;
      local_3bc = 0x6c7a7c9e;
      local_3b8 = 0x3fee80cb;
      local_3b4 = 0xaa044ae8;
      local_3b0 = 0x3fe3107f;
      local_3ac = 0xaa044ae8;
      local_3a8 = 0x3fe3107f;
      local_3a4 = 0x9dcb5782;
      local_3a0 = 0x3fe6e099;
      local_39c = 0xeee95747;
      local_398 = 0x3fe59b3a;
      local_394 = 0x33ce63a6;
      local_390 = 0x3fe825f6;
      local_38c = 0xaa044ae8;
      local_388 = 0x3fe3107f;
      local_384 = 0xe2b063e0;
      local_380 = 0x3fd96b54;
      local_37c = 0xfb224aae;
      local_378 = 0x3fd1cb20;
      local_374 = 0x58e64b23;
      local_370 = 0x3fe455de;
      local_36c = 0x78b37004;
      local_368 = 0x3feab0b1;
      local_364 = 0xe2b063e0;
      local_360 = 0x3fd96b54;
      local_35c = 0x9e3864cb;
      local_358 = 0x3fce80cf;
      local_354 = 0x58e64b23;
      local_350 = 0x3fd455de;
      local_34c = 0x84ec636b;
      local_348 = 0x3fd6e097;
      local_344 = 0xfb224aae;
      local_340 = 0x3fd1cb20;
      local_33c = 0x9e3864cb;
      local_338 = 0x3fce80cf;
      local_334 = 0x9e3864cb;
      local_330 = 0x3fce80cf;
      local_32c = 0xfb224aae;
      local_328 = 0x3fd1cb20;
      local_324 = 0xe2b063e0;
      local_320 = 0x3fd96b54;
      local_31c = 0x84ec636b;
      local_318 = 0x3fd6e097;
      local_314 = 0x272862f6;
      local_310 = 0x3fc455da;
      local_30c = 0x8226b64d;
      local_308 = 0x3fb455dd;
      local_304 = 0x8226b64d;
      local_300 = 0x3fb455dd;
      local_2fc = 0x8226b64d;
      local_2f8 = 0x3fb455dd;
      local_2f4 = 0x9e3864cb;
      local_2f0 = 0x3fbe80cf;
      local_2ec = 0x8226b64d;
      local_2e8 = 0x3fb455dd;
      local_2e4 = 0xeb851eb8;
      local_2e0 = 0x3f9eb851;
      local_2dc = 0x1c6007fd;
      local_2d8 = 0x3fa164bf;
      local_2d4 = 0x42fd809f;
      local_2d0 = 0x3fa36d55;
      local_2cc = 0x272862f6;
      local_2c8 = 0x3fc455da;
      local_2c4 = 0x9e3864cb;
      local_2c0 = 0x3fbe80cf;
      local_2bc = 0xeb851eb8;
      local_2b8 = 0x3f9eb851;
      local_2b4 = 0xeb851eb8;
      local_2b0 = 0x3f9eb851;
      local_2ac = 0x42fd809f;
      local_2a8 = 0x3fa36d55;
      local_2a4 = 0x9e3864cb;
      local_2a0 = 0x3fbe80cf;
      local_29c = 0x1c6007fd;
      local_298 = 0x3fa164bf;
      local_294 = 0xeb851eb8;
      local_290 = 0x3f9eb851;
      local_28c = 0xeb851eb8;
      local_288 = 0x3f9eb851;
      local_284 = 0xeb851eb8;
      local_280 = 0x3f9eb851;
      local_27c = 0xeb851eb8;
      local_278 = 0x3f9eb851;
      local_274 = 0xeb851eb8;
      local_270 = 0x3f9eb851;
      local_26c = 0x1c6007fd;
      local_268 = 0x3fa164bf;
      local_264 = 0x1c6007fd;
      local_260 = 0x3fa164bf;
      local_25c = 0xeb851eb8;
      local_258 = 0x3f9eb851;
      local_254 = 0xeb851eb8;
      local_250 = 0x3f9eb851;
      local_24c = 0xeb851eb8;
      local_248 = 0x3f9eb851;
      local_244 = 0x1c6007fd;
      local_240 = 0x3fa164bf;
      local_23c = 0x1c6007fd;
      local_238 = 0x3fa164bf;
      local_234 = 0xeb851eb8;
      local_230 = 0x3f9eb851;
      local_22c = 0xeb851eb8;
      local_228 = 0x3f9eb851;
      local_224 = 0xeb851eb8;
      local_220 = 0x3f9eb851;
      local_21c = 0xeb851eb8;
      local_218 = 0x3f9eb851;
      local_214 = 0xeb851eb8;
      local_210 = 0x3f9eb851;
      local_20c = 0xeb851eb8;
      local_208 = 0x3f9eb851;
      local_204 = 0xeb851eb8;
      local_200 = 0x3f9eb851;
      local_1fc = 0xeb851eb8;
      local_1f8 = 0x3f9eb851;
      local_1f4 = 0xeb851eb8;
      local_1f0 = 0x3f9eb851;
      local_1ec = 0xeb851eb8;
      local_1e8 = 0x3f9eb851;
      local_1e4 = 0xeb851eb8;
      local_1e0 = 0x3f9eb851;
      local_1dc = 0xeb851eb8;
      local_1d8 = 0x3f9eb851;
      local_1d4 = 0xeb851eb8;
      local_1d0 = 0x3f9eb851;
      local_1cc = 0xeb851eb8;
      local_1c8 = 0x3f9eb851;
      local_1c4 = 0x1c6007fd;
      local_1c0 = 0x3fa164bf;
      local_1bc = 0x1c6007fd;
      local_1b8 = 0x3fa164bf;
      local_1b4 = 0xeb851eb8;
      local_1b0 = 0x3f9eb851;
      local_1ac = 0xeb851eb8;
      local_1a8 = 0x3f9eb851;
      local_1a4 = 0xeb851eb8;
      local_1a0 = 0x3f9eb851;
      local_19c = 0xeb851eb8;
      local_198 = 0x3f9eb851;
      local_194 = 0xeb851eb8;
      local_190 = 0x3f9eb851;
      local_18c = 0xeb851eb8;
      local_188 = 0x3f9eb851;
      local_184 = 0xeb851eb8;
      local_180 = 0x3f9eb851;
      local_17c = 0xeb851eb8;
      local_178 = 0x3f9eb851;
      local_174 = 0xeb851eb8;
      local_170 = 0x3f9eb851;
      local_16c = 0xeb851eb8;
      local_168 = 0x3f9eb851;
      local_164 = 0xeb851eb8;
      local_160 = 0x3f9eb851;
      local_15c = 0xeb851eb8;
      local_158 = 0x3f9eb851;
      local_154 = 0xeb851eb8;
      local_150 = 0x3f9eb851;
      local_14c = 0xeb851eb8;
      local_148 = 0x3f9eb851;
      local_144 = 0xeb851eb8;
      local_140 = 0x3f9eb851;
      local_13c = 0xeb851eb8;
      local_138 = 0x3f9eb851;
      local_134 = 0xeb851eb8;
      local_130 = 0x3f9eb851;
      local_12c = 0xeb851eb8;
      local_128 = 0x3f9eb851;
      local_124 = 0xeb851eb8;
      local_120 = 0x3f9eb851;
      local_11c = 0xeb851eb8;
      local_118 = 0x3f9eb851;
      local_114 = 0xeb851eb8;
      local_110 = 0x3f9eb851;
      local_10c = 0xeb851eb8;
      local_108 = 0x3f9eb851;
      local_104 = 0xeb851eb8;
      local_100 = 0x3f9eb851;
      local_fc = 0xeb851eb8;
      local_f8 = 0x3f9eb851;
      local_f4 = 0xeb851eb8;
      local_f0 = 0x3f9eb851;
      local_ec = 0xeb851eb8;
      local_e8 = 0x3f9eb851;
      local_e4 = 0xeb851eb8;
      local_e0 = 0x3f9eb851;
      local_dc = 0xeb851eb8;
      local_d8 = 0x3f9eb851;
      local_d4 = 0xeb851eb8;
      local_d0 = 0x3f9eb851;
      local_cc = 0xeb851eb8;
      local_c8 = 0x3f9eb851;
      local_c4 = 0xeb851eb8;
      local_c0 = 0x3f9eb851;
      local_bc = 0xeb851eb8;
      local_b8 = 0x3f9eb851;
      local_b4 = 0xeb851eb8;
      local_b0 = 0x3f9eb851;
      local_ac = 0xeb851eb8;
      local_a8 = 0x3f9eb851;
      local_a4 = 0xeb851eb8;
      local_a0 = 0x3f9eb851;
      local_9c = 0xeb851eb8;
      local_98 = 0x3f9eb851;
      local_94 = 0xeb851eb8;
      local_90 = 0x3f9eb851;
      local_8c = 0xeb851eb8;
      local_88 = 0x3f9eb851;
      local_84 = 0xeb851eb8;
      local_80 = 0x3f9eb851;
      local_7c = 0xeb851eb8;
      local_78 = 0x3f9eb851;
      local_74 = 0xeb851eb8;
      local_70 = 0x3f9eb851;
      local_6c = 0xeb851eb8;
      local_68 = 0x3f9eb851;
      local_64 = 0xeb851eb8;
      local_60 = 0x3f9eb851;
      local_5c = 0xeb851eb8;
      local_58 = 0x3f9eb851;
      local_54 = 0xeb851eb8;
      local_50 = 0x3f9eb851;
      local_4c = 0xeb851eb8;
      local_48 = 0x3f9eb851;
      local_44 = 0xeb851eb8;
      local_40 = 0x3f9eb851;
      local_3c = 0xeb851eb8;
      local_38 = 0x3f9eb851;
      local_34 = 0xeb851eb8;
      local_30 = 0x3f9eb851;
      goto LAB_08058c26;
    }
    local_66c._0_4_ = 0xda8bd231;
    local_66c._4_4_ = 0x3fd62afd;
    local_664 = 0xda8bd231;
    local_660 = 0x3fd62afd;
    local_65c = 0x4473cd57;
    local_658 = 0x3fcf4bbe;
    local_654 = 0xf737da62;
    local_650 = 0x3fd38f57;
    local_64c = 0xe8e1d649;
    local_648 = 0x3fd4dd2a;
    local_644 = 0x13e3e293;
    local_640 = 0x3fd0f3b2;
    local_63c = 0xda8bd231;
    local_638 = 0x3fd62afd;
    local_634 = 0x611fd588;
    local_630 = 0x3fdcb018;
    local_62c = 0x6f75d9a1;
    local_628 = 0x3fdb6245;
    local_624 = 0xda8bd231;
    local_620 = 0x3fd62afd;
    local_61c = 0xf737da62;
    local_618 = 0x3fd38f57;
    local_614 = 0x52c9d170;
    local_610 = 0x3fddfdeb;
    local_60c = 0xf737da62;
    local_608 = 0x3fe38f57;
    local_604 = 0x13e3e293;
    local_600 = 0x3fe0f3b2;
    local_5fc = 0x4473cd57;
    local_5f8 = 0x3fdf4bbe;
    local_5f4 = 0x8cb8e087;
    local_5f0 = 0x3fe19a9b;
    local_5ec = 0x13e3e293;
    local_5e8 = 0x3fe0f3b2;
    local_5e4 = 0x52c9d170;
    local_5e0 = 0x3fddfdeb;
    local_5dc = 0x13e3e293;
    local_5d8 = 0x3fe0f3b2;
    local_5d4 = 0xb356da01;
    local_5d0 = 0x3fe778ce;
    local_5cc = 0x96aad1d0;
    local_5c8 = 0x3fea1474;
    local_5c4 = 0x61b6d43d;
    local_5c0 = 0x3fe58414;
    local_5bc = 0x9b0ee49f;
    local_5b8 = 0x3fe04cc8;
    local_5b4 = 0x9b0ee49f;
    local_5b0 = 0x3fe04cc8;
    local_5ac = 0xc1acde1a;
    local_5a8 = 0x3fe62afb;
    local_5a4 = 0x8854cdb8;
    local_5a0 = 0x3feb6247;
    local_59c = 0x96aad1d0;
    local_598 = 0x3fea1474;
    local_594 = 0xc1acde1a;
    local_590 = 0x3fe62afb;
    local_58c = 0xf737da62;
    local_588 = 0x3fe38f57;
    local_584 = 0xf737da62;
    local_580 = 0x3fe38f57;
    local_57c = 0xc1acde1a;
    local_578 = 0x3fe62afb;
    local_574 = 0x7e62dc6e;
    local_570 = 0x3fe2e86e;
    local_56c = 0x611fd588;
    local_568 = 0x3fdcb018;
    local_564 = 0x7e62dc6e;
    local_560 = 0x3fe2e86e;
    local_55c = 0xb356da01;
    local_558 = 0x3fe778ce;
    local_554 = 0xb356da01;
    local_550 = 0x3fe778ce;
    local_54c = 0x8854cdb8;
    local_548 = 0x3feb6247;
    local_544 = 0x45a1cac1;
    local_540 = 0x3ff0f3b6;
    local_53c = 0xc3dee782;
    local_538 = 0x3ff14725;
    local_534 = 0xbd48cb4b;
    local_530 = 0x3feff2a7;
    local_52c = 0x96aad1d0;
    local_528 = 0x3fea1474;
    local_524 = 0x700cd856;
    local_520 = 0x3fe43641;
    local_51c = 0xb356da01;
    local_518 = 0x3fe778ce;
    local_514 = 0xbd48cb4b;
    local_510 = 0x3feff2a7;
    local_50c = 0xa1cac083;
    local_508 = 0x3ff43645;
    local_504 = 0xa1cac083;
    local_500 = 0x3ff43645;
    local_4fc = 0xc3dee782;
    local_4f8 = 0x3ff14725;
    local_4f4 = 0x374bc6a8;
    local_4f0 = 0x3ff24189;
    local_4ec = 0x9374bc6a;
    local_4e8 = 0x3ff58418;
    local_4e4 = 0x11b1d92b;
    local_4e0 = 0x3ff5d788;
    local_4dc = 0xa1cac083;
    local_4d8 = 0x3ff43645;
    local_4d4 = 0x374bc6a8;
    local_4d0 = 0x3ff24189;
    local_4cc = 0xf2d3c793;
    local_4c8 = 0x3fed5703;
    local_4c4 = 0xcccccccd;
    local_4c0 = 0x3ff04ccc;
    local_4bc = 0x8c3f3e0;
    local_4b8 = 0x3ff6d1e1;
    local_4b4 = 0x11b1d92b;
    local_4b0 = 0x3ff5d788;
    local_4ac = 0x374bc6a8;
    local_4a8 = 0x3ff24189;
    local_4a4 = 0xb020c49c;
    local_4a0 = 0x3ff2e872;
    local_49c = 0xbd48cb4b;
    local_498 = 0x3feff2a7;
    local_494 = 0x79fec99f;
    local_490 = 0x3fecb01a;
    local_48c = 0xa1cac083;
    local_488 = 0x3ff43645;
    local_484 = 0x11b1d92b;
    local_480 = 0x3ff5d788;
    local_47c = 0x28f5c28f;
    local_478 = 0x3ff38f5c;
    local_474 = 0xc3dee782;
    local_470 = 0x3ff14725;
    local_46c = 0xa500d5e9;
    local_468 = 0x3fe8c6a1;
    local_464 = 0x3a81dc0e;
    local_460 = 0x3fe6d1e5;
    local_45c = 0x45a1cac1;
    local_458 = 0x3ff0f3b6;
    local_454 = 0x8feef5ed;
    local_450 = 0x3ff62af7;
    local_44c = 0x8a86d71f;
    local_448 = 0x3ff67e71;
    local_444 = 0xa732df50;
    local_440 = 0x3ff3e2cb;
    local_43c = 0xc3dee782;
    local_438 = 0x3ff14725;
    local_434 = 0xc3dee782;
    local_430 = 0x3ff14725;
    local_42c = 0x28f5c28f;
    local_428 = 0x3ff38f5c;
    local_424 = 0x9374bc6a;
    local_420 = 0x3ff58418;
    local_41c = 0x3cb3e575;
    local_418 = 0x3ff1ee0f;
    local_414 = 0x61b6d43d;
    local_410 = 0x3fe58414;
    local_40c = 0x61b6d43d;
    local_408 = 0x3fe58414;
    local_404 = 0x129cbab;
    local_400 = 0x3fec0931;
    local_3fc = 0xf2d3c793;
    local_3f8 = 0x3fed5703;
    local_3f4 = 0xbd48cb4b;
    local_3f0 = 0x3feff2a7;
    local_3ec = 0xcb9ecf64;
    local_3e8 = 0x3feea4d4;
    local_3e4 = 0x6ba8c587;
    local_3e0 = 0x3fedfded;
    local_3dc = 0xcccccccd;
    local_3d8 = 0x3ff04ccc;
    local_3d4 = 0x4473cd57;
    local_3d0 = 0x3fef4bbe;
    local_3cc = 0xbd48cb4b;
    local_3c8 = 0x3feff2a7;
    local_3c4 = 0xcb9ecf64;
    local_3c0 = 0x3feea4d4;
    local_3bc = 0x8854cdb8;
    local_3b8 = 0x3feb6247;
    local_3b4 = 0x4473cd57;
    local_3b0 = 0x3fef4bbe;
    local_3ac = 0xcccccccd;
    local_3a8 = 0x3ff04ccc;
    local_3a4 = 0xcb9ecf64;
    local_3a0 = 0x3feea4d4;
    local_39c = 0x6ba8c587;
    local_398 = 0x3fedfded;
    local_394 = 0x96aad1d0;
    local_390 = 0x3fea1474;
    local_38c = 0xf7fcfc4;
    local_388 = 0x3feabb5e;
    local_384 = 0x96aad1d0;
    local_380 = 0x3fea1474;
    local_37c = 0x700cd856;
    local_378 = 0x3fe43641;
    local_374 = 0xa500d5e9;
    local_370 = 0x3fe8c6a1;
    local_36c = 0x4473cd57;
    local_368 = 0x3fef4bbe;
    local_364 = 0xa500d5e9;
    local_360 = 0x3fe8c6a1;
    local_35c = 0x3a81dc0e;
    local_358 = 0x3fe6d1e5;
    local_354 = 0x129cbab;
    local_350 = 0x3fec0931;
    local_34c = 0x96aad1d0;
    local_348 = 0x3fea1474;
    local_344 = 0x3a81dc0e;
    local_340 = 0x3fe6d1e5;
    local_33c = 0xf737da62;
    local_338 = 0x3fe38f57;
    local_334 = 0xe8e1d649;
    local_330 = 0x3fe4dd2a;
    local_32c = 0x8854cdb8;
    local_328 = 0x3feb6247;
    local_324 = 0x2c2bd7f5;
    local_320 = 0x3fe81fb8;
    local_31c = 0x52c9d170;
    local_318 = 0x3fddfdeb;
    local_314 = 0x611fd588;
    local_310 = 0x3fdcb018;
    local_30c = 0x700cd856;
    local_308 = 0x3fe43641;
    local_304 = 0x1dd5d3dd;
    local_300 = 0x3fe96d8b;
    local_2fc = 0xa500d5e9;
    local_2f8 = 0x3fe8c6a1;
    local_2f4 = 0x58dde7a;
    local_2f0 = 0x3fe24185;
    local_2ec = 0x6f75d9a1;
    local_2e8 = 0x3fdb6245;
    local_2e4 = 0x7dcbddba;
    local_2e0 = 0x3fda1472;
    local_2dc = 0x7dcbddba;
    local_2d8 = 0x3fda1472;
    local_2d4 = 0x9b0ee49f;
    local_2d0 = 0x3fe04cc8;
    local_2cc = 0x13e3e293;
    local_2c8 = 0x3fe0f3b2;
    local_2c4 = 0xda8bd231;
    local_2c0 = 0x3fd62afd;
    local_2bc = 0x611fd588;
    local_2b8 = 0x3fccb018;
    local_2b4 = 0x13e3e293;
    local_2b0 = 0x3fd0f3b2;
    local_2ac = 0x7dcbddba;
    local_2a8 = 0x3fda1472;
    local_2a4 = 0x52c9d170;
    local_2a0 = 0x3fddfdeb;
    local_29c = 0x611fd588;
    local_298 = 0x3fdcb018;
    local_294 = 0x611fd588;
    local_290 = 0x3fdcb018;
    local_28c = 0xbddfca00;
    local_288 = 0x3fd8c6a3;
    local_284 = 0x13e3e293;
    local_280 = 0x3fd0f3b2;
    local_27c = 0x13e3e293;
    local_278 = 0x3fd0f3b2;
    local_274 = 0xda8bd231;
    local_270 = 0x3fd62afd;
    local_26c = 0x58dde7a;
    local_268 = 0x3fd24185;
    local_264 = 0x7dcbddba;
    local_260 = 0x3fca1472;
    local_25c = 0xb723ee1c;
    local_258 = 0x3fc4dd26;
    local_254 = 0xf1f2f703;
    local_250 = 0x3faf4bbf;
    local_24c = 0;
    local_248 = 0;
    local_244 = 0;
    local_240 = 0;
    local_23c = 0;
    local_238 = 0;
    local_234 = 0;
    local_230 = 0;
    local_22c = 0;
    local_228 = 0;
    local_224 = 0;
    local_220 = 0;
    local_21c = 0;
    local_218 = 0;
    local_214 = 0;
    local_210 = 0;
    local_20c = 0;
    local_208 = 0;
    local_204 = 0;
    local_200 = 0;
    local_1fc = 0;
    local_1f8 = 0;
    local_1f4 = 0;
    local_1f0 = 0;
    local_1ec = 0;
    local_1e8 = 0;
    local_1e4 = 0;
    local_1e0 = 0;
    local_1dc = 0;
    local_1d8 = 0;
    local_1d4 = 0;
    local_1d0 = 0;
    local_1cc = 0;
    local_1c8 = 0;
    local_1c4 = 0;
    local_1c0 = 0;
    local_1bc = 0;
    local_1b8 = 0;
    local_1b4 = 0;
    local_1b0 = 0;
    local_1ac = 0;
    local_1a8 = 0;
    local_1a4 = 0;
    local_1a0 = 0;
    local_19c = 0;
    local_198 = 0;
    local_194 = 0;
    local_190 = 0;
    local_18c = 0;
    local_188 = 0;
    local_184 = 0;
    local_180 = 0;
    local_17c = 0;
    local_178 = 0;
    local_174 = 0;
    local_170 = 0;
    local_16c = 0;
    local_168 = 0;
    local_164 = 0;
    local_160 = 0;
    local_15c = 0;
    local_158 = 0;
    local_154 = 0;
    local_150 = 0;
    local_14c = 0;
    local_148 = 0;
    local_144 = 0;
    local_140 = 0;
    local_13c = 0;
    local_138 = 0;
    local_134 = 0;
    local_130 = 0;
    local_12c = 0;
    local_128 = 0;
    local_124 = 0;
    local_120 = 0;
    local_11c = 0;
    local_118 = 0;
    local_114 = 0;
    local_110 = 0;
    local_10c = 0;
    local_108 = 0;
    local_104 = 0;
    local_100 = 0;
    local_fc = 0;
    local_f8 = 0;
    local_f4 = 0;
    local_f0 = 0;
    local_ec = 0;
    local_e8 = 0;
    local_e4 = 0;
    local_e0 = 0;
    local_dc = 0;
    local_d8 = 0;
    local_d4 = 0;
    local_d0 = 0;
    local_cc = 0;
    local_c8 = 0;
    local_c4 = 0;
    local_c0 = 0;
    local_bc = 0;
    local_b8 = 0;
    local_b4 = 0;
    local_b0 = 0;
    local_ac = 0;
    local_a8 = 0;
    local_a4 = 0;
    local_a0 = 0;
    local_9c = 0;
    local_98 = 0;
    local_94 = 0;
    local_90 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    local_80 = 0;
    local_7c = 0;
    local_78 = 0;
    local_74 = 0;
    local_70 = 0;
    local_6c = 0;
    local_68 = 0;
    local_64 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    local_54 = 0;
    local_50 = 0;
    local_4c = 0;
    local_48 = 0;
    local_44 = 0;
    local_40 = 0;
    local_3c = 0;
    local_38 = 0;
    local_34 = 0;
    local_30 = 0;
  }
LAB_08058c26:
  local_670 = (int)ROUND((_DAT_0805eb80 * ((double)CONCAT44(param_2,param_1) + 1.0)) / _DAT_0805eb88
                        );
  if (local_670 < 0) {
    local_670 = 0;
  }
  if (200 < local_670) {
    local_670 = 200;
  }
  return (longdouble)(double)(&local_66c)[local_670];
}


/* ==== FUN_08058cac @ 08058cac ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longdouble FUN_08058cac(undefined4 param_1,undefined4 param_2,int param_3)

{
  int local_670;
  undefined8 local_66c;
  undefined4 local_664;
  undefined4 local_660;
  undefined4 local_65c;
  undefined4 local_658;
  undefined4 local_654;
  undefined4 local_650;
  undefined4 local_64c;
  undefined4 local_648;
  undefined4 local_644;
  undefined4 local_640;
  undefined4 local_63c;
  undefined4 local_638;
  undefined4 local_634;
  undefined4 local_630;
  undefined4 local_62c;
  undefined4 local_628;
  undefined4 local_624;
  undefined4 local_620;
  undefined4 local_61c;
  undefined4 local_618;
  undefined4 local_614;
  undefined4 local_610;
  undefined4 local_60c;
  undefined4 local_608;
  undefined4 local_604;
  undefined4 local_600;
  undefined4 local_5fc;
  undefined4 local_5f8;
  undefined4 local_5f4;
  undefined4 local_5f0;
  undefined4 local_5ec;
  undefined4 local_5e8;
  undefined4 local_5e4;
  undefined4 local_5e0;
  undefined4 local_5dc;
  undefined4 local_5d8;
  undefined4 local_5d4;
  undefined4 local_5d0;
  undefined4 local_5cc;
  undefined4 local_5c8;
  undefined4 local_5c4;
  undefined4 local_5c0;
  undefined4 local_5bc;
  undefined4 local_5b8;
  undefined4 local_5b4;
  undefined4 local_5b0;
  undefined4 local_5ac;
  undefined4 local_5a8;
  undefined4 local_5a4;
  undefined4 local_5a0;
  undefined4 local_59c;
  undefined4 local_598;
  undefined4 local_594;
  undefined4 local_590;
  undefined4 local_58c;
  undefined4 local_588;
  undefined4 local_584;
  undefined4 local_580;
  undefined4 local_57c;
  undefined4 local_578;
  undefined4 local_574;
  undefined4 local_570;
  undefined4 local_56c;
  undefined4 local_568;
  undefined4 local_564;
  undefined4 local_560;
  undefined4 local_55c;
  undefined4 local_558;
  undefined4 local_554;
  undefined4 local_550;
  undefined4 local_54c;
  undefined4 local_548;
  undefined4 local_544;
  undefined4 local_540;
  undefined4 local_53c;
  undefined4 local_538;
  undefined4 local_534;
  undefined4 local_530;
  undefined4 local_52c;
  undefined4 local_528;
  undefined4 local_524;
  undefined4 local_520;
  undefined4 local_51c;
  undefined4 local_518;
  undefined4 local_514;
  undefined4 local_510;
  undefined4 local_50c;
  undefined4 local_508;
  undefined4 local_504;
  undefined4 local_500;
  undefined4 local_4fc;
  undefined4 local_4f8;
  undefined4 local_4f4;
  undefined4 local_4f0;
  undefined4 local_4ec;
  undefined4 local_4e8;
  undefined4 local_4e4;
  undefined4 local_4e0;
  undefined4 local_4dc;
  undefined4 local_4d8;
  undefined4 local_4d4;
  undefined4 local_4d0;
  undefined4 local_4cc;
  undefined4 local_4c8;
  undefined *local_4c4;
  undefined4 local_4c0;
  undefined4 local_4bc;
  undefined4 local_4b8;
  undefined4 local_4b4;
  undefined4 local_4b0;
  undefined4 local_4ac;
  undefined4 local_4a8;
  undefined4 local_4a4;
  undefined4 local_4a0;
  undefined4 local_49c;
  undefined4 local_498;
  undefined4 local_494;
  undefined4 local_490;
  undefined4 local_48c;
  undefined4 local_488;
  undefined4 local_484;
  undefined4 local_480;
  undefined4 local_47c;
  undefined4 local_478;
  undefined4 local_474;
  undefined4 local_470;
  undefined4 local_46c;
  undefined4 local_468;
  undefined4 local_464;
  undefined4 local_460;
  undefined4 local_45c;
  undefined4 local_458;
  undefined4 local_454;
  undefined4 local_450;
  undefined4 local_44c;
  undefined4 local_448;
  undefined4 local_444;
  undefined4 local_440;
  undefined4 local_43c;
  undefined4 local_438;
  undefined4 local_434;
  undefined4 local_430;
  undefined4 local_42c;
  undefined4 local_428;
  undefined4 local_424;
  undefined4 local_420;
  undefined4 local_41c;
  undefined4 local_418;
  undefined4 local_414;
  undefined4 local_410;
  undefined4 local_40c;
  undefined4 local_408;
  undefined4 local_404;
  undefined4 local_400;
  undefined4 local_3fc;
  undefined4 local_3f8;
  undefined4 local_3f4;
  undefined4 local_3f0;
  undefined4 local_3ec;
  undefined4 local_3e8;
  undefined4 local_3e4;
  undefined4 local_3e0;
  undefined4 local_3dc;
  undefined4 local_3d8;
  undefined4 local_3d4;
  undefined4 local_3d0;
  undefined4 local_3cc;
  undefined4 local_3c8;
  undefined4 local_3c4;
  undefined4 local_3c0;
  undefined4 local_3bc;
  undefined4 local_3b8;
  undefined4 local_3b4;
  undefined4 local_3b0;
  undefined4 local_3ac;
  undefined4 local_3a8;
  undefined4 local_3a4;
  undefined4 local_3a0;
  undefined4 local_39c;
  undefined4 local_398;
  undefined4 local_394;
  undefined4 local_390;
  undefined4 local_38c;
  undefined4 local_388;
  undefined4 local_384;
  undefined4 local_380;
  undefined4 local_37c;
  undefined4 local_378;
  undefined4 local_374;
  undefined4 local_370;
  undefined4 local_36c;
  undefined4 local_368;
  undefined4 local_364;
  undefined4 local_360;
  undefined4 local_35c;
  undefined4 local_358;
  undefined4 local_354;
  undefined4 local_350;
  undefined4 local_34c;
  undefined4 local_348;
  undefined4 local_344;
  undefined4 local_340;
  undefined4 local_33c;
  undefined4 local_338;
  undefined4 local_334;
  undefined4 local_330;
  undefined4 local_32c;
  undefined4 local_328;
  undefined4 local_324;
  undefined4 local_320;
  undefined4 local_31c;
  undefined4 local_318;
  undefined4 local_314;
  undefined4 local_310;
  undefined4 local_30c;
  undefined4 local_308;
  undefined4 local_304;
  undefined4 local_300;
  undefined4 local_2fc;
  undefined4 local_2f8;
  undefined4 local_2f4;
  undefined4 local_2f0;
  undefined4 local_2ec;
  undefined4 local_2e8;
  undefined4 local_2e4;
  undefined4 local_2e0;
  undefined4 local_2dc;
  undefined4 local_2d8;
  undefined4 local_2d4;
  undefined4 local_2d0;
  undefined4 local_2cc;
  undefined4 local_2c8;
  undefined4 local_2c4;
  undefined4 local_2c0;
  undefined4 local_2bc;
  undefined4 local_2b8;
  undefined4 local_2b4;
  undefined4 local_2b0;
  undefined4 local_2ac;
  undefined4 local_2a8;
  undefined4 local_2a4;
  undefined4 local_2a0;
  undefined4 local_29c;
  undefined4 local_298;
  undefined4 local_294;
  undefined4 local_290;
  undefined4 local_28c;
  undefined4 local_288;
  undefined4 local_284;
  undefined4 local_280;
  undefined4 local_27c;
  undefined4 local_278;
  undefined4 local_274;
  undefined4 local_270;
  undefined4 local_26c;
  undefined4 local_268;
  undefined4 local_264;
  undefined4 local_260;
  undefined4 local_25c;
  undefined4 local_258;
  undefined4 local_254;
  undefined4 local_250;
  undefined4 local_24c;
  undefined4 local_248;
  undefined4 local_244;
  undefined4 local_240;
  undefined4 local_23c;
  undefined4 local_238;
  undefined4 local_234;
  undefined4 local_230;
  undefined4 local_22c;
  undefined4 local_228;
  undefined4 local_224;
  undefined4 local_220;
  undefined4 local_21c;
  undefined4 local_218;
  undefined4 local_214;
  undefined4 local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 local_204;
  undefined4 local_200;
  undefined4 local_1fc;
  undefined4 local_1f8;
  undefined4 local_1f4;
  undefined4 local_1f0;
  undefined4 local_1ec;
  undefined4 local_1e8;
  undefined4 local_1e4;
  undefined4 local_1e0;
  undefined4 local_1dc;
  undefined4 local_1d8;
  undefined4 local_1d4;
  undefined4 local_1d0;
  undefined4 local_1cc;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined4 local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b4;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  undefined4 local_180;
  undefined4 local_17c;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  
  if (param_3 == 1) {
    local_66c._0_4_ = 0;
    local_66c._4_4_ = 0;
    local_664 = 0;
    local_660 = 0;
    local_65c = 0;
    local_658 = 0;
    local_654 = 0;
    local_650 = 0;
    local_64c = 0;
    local_648 = 0;
    local_644 = 0;
    local_640 = 0;
    local_63c = 0;
    local_638 = 0;
    local_634 = 0;
    local_630 = 0;
    local_62c = 0;
    local_628 = 0;
    local_624 = 0;
    local_620 = 0;
    local_61c = 0;
    local_618 = 0;
    local_614 = 0;
    local_610 = 0;
    local_60c = 0;
    local_608 = 0;
    local_604 = 0;
    local_600 = 0;
    local_5fc = 0;
    local_5f8 = 0;
    local_5f4 = 0;
    local_5f0 = 0;
    local_5ec = 0;
    local_5e8 = 0;
    local_5e4 = 0;
    local_5e0 = 0;
    local_5dc = 0;
    local_5d8 = 0;
    local_5d4 = 0;
    local_5d0 = 0;
    local_5cc = 0;
    local_5c8 = 0;
    local_5c4 = 0;
    local_5c0 = 0;
    local_5bc = 0;
    local_5b8 = 0;
    local_5b4 = 0;
    local_5b0 = 0;
    local_5ac = 0;
    local_5a8 = 0;
    local_5a4 = 0;
    local_5a0 = 0;
    local_59c = 0;
    local_598 = 0;
    local_594 = 0;
    local_590 = 0;
    local_58c = 0;
    local_588 = 0;
    local_584 = 0;
    local_580 = 0;
    local_57c = 0;
    local_578 = 0;
    local_574 = 0;
    local_570 = 0;
    local_56c = 0;
    local_568 = 0;
    local_564 = 0;
    local_560 = 0;
    local_55c = 0;
    local_558 = 0;
    local_554 = 0;
    local_550 = 0;
    local_54c = 0;
    local_548 = 0;
    local_544 = 0;
    local_540 = 0;
    local_53c = 0;
    local_538 = 0;
    local_534 = 0;
    local_530 = 0;
    local_52c = 0;
    local_528 = 0;
    local_524 = 0;
    local_520 = 0;
    local_51c = 0;
    local_518 = 0;
    local_514 = 0;
    local_510 = 0;
    local_50c = 0;
    local_508 = 0;
    local_504 = 0;
    local_500 = 0;
    local_4fc = 0;
    local_4f8 = 0;
    local_4f4 = 0;
    local_4f0 = 0;
    local_4ec = 0;
    local_4e8 = 0;
    local_4e4 = 0;
    local_4e0 = 0;
    local_4dc = 0;
    local_4d8 = 0;
    local_4d4 = 0;
    local_4d0 = 0;
    local_4cc = 0;
    local_4c8 = 0;
    local_4c4 = (undefined *)0x0;
    local_4c0 = 0;
    local_4bc = 0;
    local_4b8 = 0;
    local_4b4 = 0;
    local_4b0 = 0;
    local_4ac = 0;
    local_4a8 = 0;
    local_4a4 = 0;
    local_4a0 = 0;
    local_49c = 0;
    local_498 = 0;
    local_494 = 0;
    local_490 = 0;
    local_48c = 0;
    local_488 = 0;
    local_484 = 0;
    local_480 = 0;
    local_47c = 0;
    local_478 = 0;
    local_474 = 0;
    local_470 = 0;
    local_46c = 0;
    local_468 = 0;
    local_464 = 0;
    local_460 = 0;
    local_45c = 0;
    local_458 = 0;
    local_454 = 0;
    local_450 = 0;
    local_44c = 0;
    local_448 = 0;
    local_444 = 0;
    local_440 = 0;
    local_43c = 0;
    local_438 = 0;
    local_434 = 0;
    local_430 = 0;
    local_42c = 0;
    local_428 = 0;
    local_424 = 0;
    local_420 = 0;
    local_41c = 0;
    local_418 = 0;
    local_414 = 0;
    local_410 = 0;
    local_40c = 0;
    local_408 = 0;
    local_404 = 0;
    local_400 = 0;
    local_3fc = 0;
    local_3f8 = 0;
    local_3f4 = 0;
    local_3f0 = 0;
    local_3ec = 0;
    local_3e8 = 0;
    local_3e4 = 0;
    local_3e0 = 0;
    local_3dc = 0;
    local_3d8 = 0;
    local_3d4 = 0;
    local_3d0 = 0;
    local_3cc = 0;
    local_3c8 = 0;
    local_3c4 = 0;
    local_3c0 = 0;
    local_3bc = 0;
    local_3b8 = 0;
    local_3b4 = 0x3702cb8c;
    local_3b0 = 0x3fab439c;
    local_3ac = 0x810624dd;
    local_3a8 = 0x3fbb4395;
    local_3a4 = 0xa181c567;
    local_3a0 = 0x3fb6b858;
    local_39c = 0x5e819597;
    local_398 = 0x3fb22d13;
    local_394 = 0xc00bf43;
    local_390 = 0x3fa22d15;
    local_38c = 0xa181c567;
    local_388 = 0x3fb6b858;
    local_384 = 0x19c17226;
    local_380 = 0x3fc8fdfc;
    local_37c = 0x4f00ef13;
    local_378 = 0x3fc6b85a;
    local_374 = 0xe481f538;
    local_370 = 0x3fcb439d;
    local_36c = 0x4f00ef13;
    local_368 = 0x3fd6b85a;
    local_364 = 0x94a2b9d4;
    local_360 = 0x3fdeac10;
    local_35c = 0xa261bf38;
    local_358 = 0x3fe10a41;
    local_354 = 0xe481f538;
    local_350 = 0x3fdb439d;
    local_34c = 0x19c17226;
    local_348 = 0x3fd8fdfc;
    local_344 = 0xa0a0f4d8;
    local_340 = 0x3fe22d14;
    local_33c = 0x19c17226;
    local_338 = 0x3fe8fdfc;
    local_334 = 0x374bc6a8;
    local_330 = 0x3ff0c189;
    local_32c = 0xf1172ef1;
    local_328 = 0x3ff3989d;
    local_324 = 0x63c74fb5;
    local_320 = 0x3ff42a06;
    local_31c = 0xf1172ef1;
    local_318 = 0x3ff3989d;
    local_314 = 0xd25edd05;
    local_310 = 0x3ff22d18;
    local_30c = 0x9d1f6018;
    local_308 = 0x3ff472ba;
    local_304 = 0x36b8f9b1;
    local_300 = 0x3ffb8c54;
    local_2fc = 0x21815a08;
    local_2f8 = 0x40019bab;
    local_2f4 = 0xb702602d;
    local_2f0 = 0x400626ee;
    local_2ec = 0xc408d8ed;
    local_2e8 = 0x400afaeb;
    local_2e4 = 0x721d53ce;
    local_2e0 = 0x400d1c33;
    local_2dc = 0xfd60e94f;
    local_2d8 = 0x400b439f;
    local_2d4 = 0x672324c8;
    local_2d0 = 0x40098f61;
    local_2cc = 0xbd273d5c;
    local_2c8 = 0x4009fc6f;
    local_2c4 = 0x1a0cf180;
    local_2c0 = 0x400b67fa;
    local_2bc = 0x74299d88;
    local_2b8 = 0x400e635e;
    local_2b4 = 0xab756430;
    local_2b0 = 0x400d64e7;
    local_2ac = 0x5158b828;
    local_2a8 = 0x400a6983;
    local_2a4 = 0xfd60e94f;
    local_2a0 = 0x400b439f;
    local_29c = 0x721d53ce;
    local_298 = 0x400d1c33;
    local_294 = 0x8ec95bff;
    local_290 = 0x400d408d;
    local_28c = 0x1a0cf180;
    local_288 = 0x400b67fa;
    local_284 = 0x672324c8;
    local_280 = 0x40098f61;
    local_27c = 0xd9d3458d;
    local_278 = 0x400a20c9;
    local_274 = 0xc408d8ed;
    local_270 = 0x400afaeb;
    local_26c = 0x486ad2dd;
    local_268 = 0x400823dc;
    local_264 = 0x984a0e41;
    local_260 = 0x4004bb69;
    local_25c = 0xd1a21ea3;
    local_258 = 0x4005041d;
    local_254 = 0xb4f61672;
    local_250 = 0x4004dfc3;
    local_24c = 0x58cd20b0;
    local_248 = 0x40009d34;
    local_244 = 0x8ab0c88a;
    local_240 = 0x3ffab237;
    local_23c = 0x86983516;
    local_238 = 0x3ff823e1;
    local_234 = 0x9d1f6018;
    local_230 = 0x3ff472ba;
    local_22c = 0x7e670e2c;
    local_228 = 0x3ff30735;
    local_224 = 0x92e1ef74;
    local_220 = 0x3fefcee3;
    local_21c = 0x3621fafd;
    local_218 = 0x3fe6b858;
    local_214 = 0x50c1b973;
    local_210 = 0x3fe59587;
    local_20c = 0x50c1b973;
    local_208 = 0x3fe59587;
    local_204 = 0x50c1b973;
    local_200 = 0x3fe59587;
    local_1fc = 0xa8d21bc1;
    local_1f8 = 0x3fe749c0;
    local_1f4 = 0xc371da38;
    local_1f0 = 0x3fe626ef;
    local_1ec = 0x86013661;
    local_1e8 = 0x3fe34fe5;
    local_1e4 = 0xa261bf38;
    local_1e0 = 0x3fe10a41;
    local_1dc = 0x3461309c;
    local_1d8 = 0x3fd7db2b;
    local_1d4 = 0x4f00ef13;
    local_1d0 = 0x3fc6b85a;
    local_1cc = 0x84406c01;
    local_1c8 = 0x3fc472b8;
    local_1c4 = 0x7a02fb5d;
    local_1c0 = 0x3fcfcee1;
    local_1bc = 0x7a02fb5d;
    local_1b8 = 0x3fcfcee1;
    local_1b4 = 0x84406c01;
    local_1b0 = 0x3fc472b8;
    local_1ac = 0xa181c567;
    local_1a8 = 0x3fb6b858;
    local_1a4 = 0x5e819597;
    local_1a0 = 0x3fb22d13;
    local_19c = 0x3702cb8c;
    local_198 = 0x3fab439c;
    local_194 = 0xc00bf43;
    local_190 = 0x3fa22d15;
    local_18c = 0xc00bf43;
    local_188 = 0x3fa22d15;
    local_184 = 0xc00bf43;
    local_180 = 0x3f922d15;
    local_17c = 0xc00bf43;
    local_178 = 0x3f922d15;
    local_174 = 0xc00bf43;
    local_170 = 0x3f922d15;
    local_16c = 0xc00bf43;
    local_168 = 0x3f922d15;
    local_164 = 0xc00bf43;
    local_160 = 0x3f922d15;
    local_15c = 0xc00bf43;
    local_158 = 0x3f922d15;
    local_154 = 0xc00bf43;
    local_150 = 0x3f922d15;
    local_14c = 0xc00bf43;
    local_148 = 0x3f922d15;
    local_144 = 0xc00bf43;
    local_140 = 0x3f922d15;
    local_13c = 0xc00bf43;
    local_138 = 0x3f922d15;
    local_134 = 0xc00bf43;
    local_130 = 0x3f922d15;
    local_12c = 0xc00bf43;
    local_128 = 0x3f922d15;
    local_124 = 0xc00bf43;
    local_120 = 0x3f922d15;
    local_11c = 0xc00bf43;
    local_118 = 0x3f922d15;
    local_114 = 0xc00bf43;
    local_110 = 0x3f922d15;
    local_10c = 0xc00bf43;
    local_108 = 0x3f922d15;
    local_104 = 0xc00bf43;
    local_100 = 0x3f922d15;
    local_fc = 0xc00bf43;
    local_f8 = 0x3f922d15;
    local_f4 = 0xc00bf43;
    local_f0 = 0x3f922d15;
    local_ec = 0xc00bf43;
    local_e8 = 0x3f922d15;
    local_e4 = 0xc00bf43;
    local_e0 = 0x3f922d15;
    local_dc = 0xc00bf43;
    local_d8 = 0x3f922d15;
    local_d4 = 0xc00bf43;
    local_d0 = 0x3f922d15;
    local_cc = 0xc00bf43;
    local_c8 = 0x3f922d15;
    local_c4 = 0xc00bf43;
    local_c0 = 0x3f922d15;
    local_bc = 0xc00bf43;
    local_b8 = 0x3f922d15;
    local_b4 = 0xc00bf43;
    local_b0 = 0x3f922d15;
    local_ac = 0xc00bf43;
    local_a8 = 0x3f922d15;
    local_a4 = 0xc00bf43;
    local_a0 = 0x3f922d15;
    local_9c = 0xc00bf43;
    local_98 = 0x3f922d15;
    local_94 = 0xc00bf43;
    local_90 = 0x3f922d15;
    local_8c = 0xc00bf43;
    local_88 = 0x3f922d15;
    local_84 = 0xc00bf43;
    local_80 = 0x3f922d15;
    local_7c = 0xc00bf43;
    local_78 = 0x3f922d15;
    local_74 = 0xc00bf43;
    local_70 = 0x3f922d15;
    local_6c = 0xc00bf43;
    local_68 = 0x3f922d15;
    local_64 = 0xc00bf43;
    local_60 = 0x3f922d15;
    local_5c = 0xc00bf43;
    local_58 = 0x3f922d15;
    local_54 = 0xc00bf43;
    local_50 = 0x3f922d15;
    local_4c = 0xc00bf43;
    local_48 = 0x3f922d15;
    local_44 = 0xc00bf43;
    local_40 = 0x3f922d15;
    local_3c = 0xc00bf43;
    local_38 = 0x3f922d15;
    local_34 = 0xc00bf43;
    local_30 = 0x3f922d15;
  }
  else {
    if (param_3 < 2) {
      if (param_3 == 0) {
        local_66c._0_4_ = 0;
        local_66c._4_4_ = 0;
        local_664 = 0;
        local_660 = 0;
        local_65c = 0;
        local_658 = 0;
        local_654 = 0;
        local_650 = 0;
        local_64c = 0;
        local_648 = 0;
        local_644 = 0;
        local_640 = 0;
        local_63c = 0;
        local_638 = 0;
        local_634 = 0;
        local_630 = 0;
        local_62c = 0;
        local_628 = 0;
        local_624 = 0;
        local_620 = 0;
        local_61c = 0;
        local_618 = 0;
        local_614 = 0;
        local_610 = 0;
        local_60c = 0;
        local_608 = 0;
        local_604 = 0;
        local_600 = 0;
        local_5fc = 0;
        local_5f8 = 0;
        local_5f4 = 0;
        local_5f0 = 0;
        local_5ec = 0;
        local_5e8 = 0;
        local_5e4 = 0;
        local_5e0 = 0;
        local_5dc = 0;
        local_5d8 = 0;
        local_5d4 = 0;
        local_5d0 = 0;
        local_5cc = 0;
        local_5c8 = 0;
        local_5c4 = 0;
        local_5c0 = 0;
        local_5bc = 0;
        local_5b8 = 0;
        local_5b4 = 0;
        local_5b0 = 0;
        local_5ac = 0;
        local_5a8 = 0;
        local_5a4 = 0;
        local_5a0 = 0;
        local_59c = 0;
        local_598 = 0;
        local_594 = 0;
        local_590 = 0;
        local_58c = 0;
        local_588 = 0;
        local_584 = 0;
        local_580 = 0;
        local_57c = 0;
        local_578 = 0;
        local_574 = 0;
        local_570 = 0;
        local_56c = 0;
        local_568 = 0;
        local_564 = 0;
        local_560 = 0;
        local_55c = 0;
        local_558 = 0;
        local_554 = 0;
        local_550 = 0;
        local_54c = 0;
        local_548 = 0;
        local_544 = 0;
        local_540 = 0;
        local_53c = 0;
        local_538 = 0;
        local_534 = 0;
        local_530 = 0;
        local_52c = 0;
        local_528 = 0;
        local_524 = 0;
        local_520 = 0;
        local_51c = 0;
        local_518 = 0;
        local_514 = 0;
        local_510 = 0;
        local_50c = 0;
        local_508 = 0;
        local_504 = 0;
        local_500 = 0;
        local_4fc = 0;
        local_4f8 = 0;
        local_4f4 = 0;
        local_4f0 = 0;
        local_4ec = 0;
        local_4e8 = 0;
        local_4e4 = 0;
        local_4e0 = 0;
        local_4dc = 0;
        local_4d8 = 0;
        local_4d4 = 0;
        local_4d0 = 0;
        local_4cc = 0;
        local_4c8 = 0;
        local_4c4 = (undefined *)0x0;
        local_4c0 = 0;
        local_4bc = 0;
        local_4b8 = 0;
        local_4b4 = 0;
        local_4b0 = 0;
        local_4ac = 0;
        local_4a8 = 0;
        local_4a4 = 0;
        local_4a0 = 0;
        local_49c = 0;
        local_498 = 0;
        local_494 = 0;
        local_490 = 0;
        local_48c = 0;
        local_488 = 0;
        local_484 = 0;
        local_480 = 0;
        local_47c = 0;
        local_478 = 0;
        local_474 = 0;
        local_470 = 0;
        local_46c = 0;
        local_468 = 0;
        local_464 = 0;
        local_460 = 0;
        local_45c = 0x3c2dadb8;
        local_458 = 0x3f93152f;
        local_454 = 0x3542d7ec;
        local_450 = 0x3fac9fca;
        local_44c = 0xd8e6b683;
        local_448 = 0x3fb0b28b;
        local_444 = 0xd8e6b683;
        local_440 = 0x3fb0b28b;
        local_43c = 0x66376c7e;
        local_438 = 0x3fb7da7e;
        local_434 = 0xc100e6b0;
        local_430 = 0x3fba3d1c;
        local_42c = 0xda448494;
        local_428 = 0x3fbc9fc6;
        local_424 = 0x62131a8f;
        local_420 = 0x3fc6a92e;
        local_41c = 0x311e85fd;
        local_418 = 0x3fcb6e7a;
        local_414 = 0x62131a8f;
        local_410 = 0x3fc6a92e;
        local_40c = 0x48cf7caa;
        local_408 = 0x3fc44684;
        local_404 = 0x311e85fd;
        local_400 = 0x3fcb6e7a;
        local_3fc = 0x14f8b6;
        local_3f8 = 0x3fd019e3;
        local_3f4 = 0x17dae819;
        local_3f0 = 0x3fc90bd0;
        local_3ec = 0x55714b9d;
        local_3e8 = 0x3fc577d9;
        local_3e4 = 0x62131a8f;
        local_3e0 = 0x3fc6a92e;
        local_3dc = 0xf3882279;
        local_3d8 = 0x3fbf0270;
        local_3d4 = 0x66376c7e;
        local_3d0 = 0x3fb7da7e;
        local_3cc = 0x2f8bdec6;
        local_3c8 = 0x3fc1e3da;
        local_3c4 = 0x3c2dadb8;
        local_3c0 = 0x3fc3152f;
        local_3bc = 0xda448494;
        local_3b8 = 0x3fbc9fc6;
        local_3b4 = 0xe9acd764;
        local_3b0 = 0x3fb31530;
        local_3ac = 0xd8e6b683;
        local_3a8 = 0x3fb0b28b;
        local_3a4 = 0xe9acd764;
        local_3a0 = 0x3fb31530;
        local_39c = 0xd8e6b683;
        local_398 = 0x3fb0b28b;
        local_394 = 0xb8b842d2;
        local_390 = 0x3fa7da7c;
        local_38c = 0xb8b842d2;
        local_388 = 0x3fa7da7c;
        local_384 = 0xd8e6b683;
        local_380 = 0x3fb0b28b;
        local_37c = 0xd8e6b683;
        local_378 = 0x3fb0b28b;
        local_374 = 0x3542d7ec;
        local_370 = 0x3fac9fca;
        local_36c = 0x972c0110;
        local_368 = 0x3fa31532;
        local_364 = 0xeb5f89fe;
        local_360 = 0x3f831531;
        local_35c = 0x3542d7ec;
        local_358 = 0x3fac9fca;
        local_354 = 0x3542d7ec;
        local_350 = 0x3fac9fca;
        local_34c = 0x3542d7ec;
        local_348 = 0x3fac9fca;
        local_344 = 0x8665e02f;
        local_340 = 0x3fc0b28d;
        local_33c = 0x2f8bdec6;
        local_338 = 0x3fc1e3da;
        local_334 = 0x3c2dadb8;
        local_330 = 0x3fc3152f;
        local_32c = 0x3c2dadb8;
        local_328 = 0x3fc3152f;
        local_324 = 0x55714b9d;
        local_320 = 0x3fc577d9;
        local_31c = 0x247cb70b;
        local_318 = 0x3fca3d25;
        local_314 = 0xb391926;
        local_310 = 0x3fc7da7b;
        local_30c = 0x48cf7caa;
        local_308 = 0x3fc44684;
        local_304 = 0xda448494;
        local_300 = 0x3fbc9fc6;
        local_2fc = 0xc100e6b0;
        local_2f8 = 0x3fba3d1c;
        local_2f4 = 0x2f8bdec6;
        local_2f0 = 0x3fc1e3da;
        local_2ec = 0x55714b9d;
        local_2e8 = 0x3fc577d9;
        local_2e4 = 0x247cb70b;
        local_2e0 = 0x3fca3d25;
        local_2dc = 0x247cb70b;
        local_2d8 = 0x3fca3d25;
        local_2d4 = 0xb391926;
        local_2d0 = 0x3fc7da7b;
        local_2cc = 0xe6e65387;
        local_2c8 = 0x3fcdd11b;
        local_2c4 = 0xe79aae6d;
        local_2c0 = 0x3fd27c88;
        local_2bc = 0xf3882279;
        local_2b8 = 0x3fcf0270;
        local_2b4 = 0xf3882279;
        local_2b0 = 0x3fcf0270;
        local_2ac = 0x9e2bcf92;
        local_2a8 = 0x3fd9a47a;
        local_2a4 = 0x6d86ec18;
        local_2a0 = 0x3fe0b28b;
        local_29c = 0xa4723ab0;
        local_298 = 0x3fe23033;
        local_294 = 0x8bf7f067;
        local_290 = 0x3fe492d9;
        local_28c = 0xc2e33eff;
        local_288 = 0x3fe61081;
        local_284 = 0x24180d3d;
        local_280 = 0x3fe7da7d;
        local_27c = 0xa4228998;
        local_278 = 0x3fefe76e;
        local_274 = 0x55714b9d;
        local_270 = 0x3ff577d9;
        local_26c = 0xc8754f37;
        local_268 = 0x3ff9f0cd;
        local_264 = 0x7f23cc8e;
        local_260 = 0x40023030;
        local_25c = 0xbb05faec;
        local_258 = 0x400b5b61;
        local_254 = 0xe22e5de1;
        local_250 = 0x4013913b;
        local_24c = 0x3a53b8e5;
        local_248 = 0x401adf58;
        local_244 = 0x538ef34d;
        local_240 = 0x40218474;
        local_23c = 0xbac710cb;
        local_238 = 0x4025cdb8;
        local_234 = 0x4dd2f1aa;
        local_230 = 0x40283062;
        local_22c = 0x154c985f;
        local_228 = 0x4026ca8c;
        local_224 = 0x3996fa83;
        local_220 = 0x4022565d;
        local_21c = 0xeef5ec81;
        local_218 = 0x4019b78f;
        local_214 = 0x9c23b795;
        local_210 = 0x4010bc16;
        local_20c = 0x62e09fe8;
        local_208 = 0x40040d45;
        local_204 = 0x7a8d64d8;
        local_200 = 0x3ff44688;
        local_1fc = 0xcf206424;
        local_1f8 = 0x3fe4df2e;
        local_1f4 = 0x85b18549;
        local_1f0 = 0x3fdc0720;
        local_1ec = 0x311e85fd;
        local_1e8 = 0x3fcb6e7a;
        local_1e4 = 0x3542d7ec;
        local_1e0 = 0x3fac9fca;
        local_1dc = 0x3c2dadb8;
        local_1d8 = 0x3f93152f;
        local_1d4 = 0x3c2dadb8;
        local_1d0 = 0x3f93152f;
        local_1cc = 0x972c0110;
        local_1c8 = 0x3fa31532;
        local_1c4 = 0x3c2dadb8;
        local_1c0 = 0x3f93152f;
        local_1bc = 0x3c2dadb8;
        local_1b8 = 0x3f93152f;
        local_1b4 = 0x3c2dadb8;
        local_1b0 = 0x3f93152f;
        local_1ac = 0x3c2dadb8;
        local_1a8 = 0x3f93152f;
        local_1a4 = 0x3c2dadb8;
        local_1a0 = 0x3f93152f;
        local_19c = 0x3c2dadb8;
        local_198 = 0x3f93152f;
        local_194 = 0x3c2dadb8;
        local_190 = 0x3f93152f;
        local_18c = 0x3c2dadb8;
        local_188 = 0x3f93152f;
        local_184 = 0x3c2dadb8;
        local_180 = 0x3f93152f;
        local_17c = 0x3c2dadb8;
        local_178 = 0x3f93152f;
        local_174 = 0x3c2dadb8;
        local_170 = 0x3f93152f;
        local_16c = 0x3c2dadb8;
        local_168 = 0x3f93152f;
        local_164 = 0x3c2dadb8;
        local_160 = 0x3f93152f;
        local_15c = 0x3c2dadb8;
        local_158 = 0x3f93152f;
        local_154 = 0x3c2dadb8;
        local_150 = 0x3f93152f;
        local_14c = 0x3c2dadb8;
        local_148 = 0x3f93152f;
        local_144 = 0x3c2dadb8;
        local_140 = 0x3f93152f;
        local_13c = 0x3c2dadb8;
        local_138 = 0x3f93152f;
        local_134 = 0x3c2dadb8;
        local_130 = 0x3f93152f;
        local_12c = 0x3c2dadb8;
        local_128 = 0x3f93152f;
        local_124 = 0x3c2dadb8;
        local_120 = 0x3f93152f;
        local_11c = 0x3c2dadb8;
        local_118 = 0x3f93152f;
        local_114 = 0x3c2dadb8;
        local_110 = 0x3f93152f;
        local_10c = 0x3c2dadb8;
        local_108 = 0x3f93152f;
        local_104 = 0x3c2dadb8;
        local_100 = 0x3f93152f;
        local_fc = 0x3c2dadb8;
        local_f8 = 0x3f93152f;
        local_f4 = 0x3c2dadb8;
        local_f0 = 0x3f93152f;
        local_ec = 0x3c2dadb8;
        local_e8 = 0x3f93152f;
        local_e4 = 0x3c2dadb8;
        local_e0 = 0x3f93152f;
        local_dc = 0x3c2dadb8;
        local_d8 = 0x3f93152f;
        local_d4 = 0x3c2dadb8;
        local_d0 = 0x3f93152f;
        local_cc = 0x3c2dadb8;
        local_c8 = 0x3f93152f;
        local_c4 = 0x3c2dadb8;
        local_c0 = 0x3f93152f;
        local_bc = 0x3c2dadb8;
        local_b8 = 0x3f93152f;
        local_b4 = 0x3c2dadb8;
        local_b0 = 0x3f93152f;
        local_ac = 0x3c2dadb8;
        local_a8 = 0x3f93152f;
        local_a4 = 0x3c2dadb8;
        local_a0 = 0x3f93152f;
        local_9c = 0x3c2dadb8;
        local_98 = 0x3f93152f;
        local_94 = 0x3c2dadb8;
        local_90 = 0x3f93152f;
        local_8c = 0x3c2dadb8;
        local_88 = 0x3f93152f;
        local_84 = 0x3c2dadb8;
        local_80 = 0x3f93152f;
        local_7c = 0x3c2dadb8;
        local_78 = 0x3f93152f;
        local_74 = 0x3c2dadb8;
        local_70 = 0x3f93152f;
        local_6c = 0x3c2dadb8;
        local_68 = 0x3f93152f;
        local_64 = 0x3c2dadb8;
        local_60 = 0x3f93152f;
        local_5c = 0x3c2dadb8;
        local_58 = 0x3f93152f;
        local_54 = 0x3c2dadb8;
        local_50 = 0x3f93152f;
        local_4c = 0x3c2dadb8;
        local_48 = 0x3f93152f;
        local_44 = 0x3c2dadb8;
        local_40 = 0x3f93152f;
        local_3c = 0x3c2dadb8;
        local_38 = 0x3f93152f;
        local_34 = 0x3c2dadb8;
        local_30 = 0x3f93152f;
        goto LAB_0805ca8e;
      }
    }
    else if (param_3 == 2) {
      local_66c._0_4_ = 0;
      local_66c._4_4_ = 0;
      local_664 = 0;
      local_660 = 0;
      local_65c = 0;
      local_658 = 0;
      local_654 = 0;
      local_650 = 0;
      local_64c = 0;
      local_648 = 0;
      local_644 = 0;
      local_640 = 0;
      local_63c = 0;
      local_638 = 0;
      local_634 = 0;
      local_630 = 0;
      local_62c = 0;
      local_628 = 0;
      local_624 = 0;
      local_620 = 0;
      local_61c = 0;
      local_618 = 0;
      local_614 = 0;
      local_610 = 0;
      local_60c = 0;
      local_608 = 0;
      local_604 = 0;
      local_600 = 0;
      local_5fc = 0;
      local_5f8 = 0;
      local_5f4 = 0;
      local_5f0 = 0;
      local_5ec = 0;
      local_5e8 = 0;
      local_5e4 = 0;
      local_5e0 = 0;
      local_5dc = 0;
      local_5d8 = 0;
      local_5d4 = 0;
      local_5d0 = 0;
      local_5cc = 0;
      local_5c8 = 0;
      local_5c4 = 0;
      local_5c0 = 0;
      local_5bc = 0;
      local_5b8 = 0;
      local_5b4 = 0;
      local_5b0 = 0;
      local_5ac = 0;
      local_5a8 = 0;
      local_5a4 = 0;
      local_5a0 = 0;
      local_59c = 0;
      local_598 = 0;
      local_594 = 0;
      local_590 = 0;
      local_58c = 0;
      local_588 = 0;
      local_584 = 0;
      local_580 = 0;
      local_57c = 0;
      local_578 = 0;
      local_574 = 0;
      local_570 = 0;
      local_56c = 0;
      local_568 = 0;
      local_564 = 0;
      local_560 = 0;
      local_55c = 0;
      local_558 = 0;
      local_554 = 0;
      local_550 = 0;
      local_54c = 0;
      local_548 = 0;
      local_544 = 0;
      local_540 = 0;
      local_53c = 0;
      local_538 = 0;
      local_534 = 0;
      local_530 = 0;
      local_52c = 0;
      local_528 = 0;
      local_524 = 0;
      local_520 = 0;
      local_51c = 0;
      local_518 = 0;
      local_514 = 0;
      local_510 = 0;
      local_50c = 0;
      local_508 = 0;
      local_504 = 0;
      local_500 = 0;
      local_4fc = 0x7f90d9d7;
      local_4f8 = 0x3fdb1066;
      local_4f4 = 0x7a28bb1;
      local_4f0 = 0x3fed863e;
      local_4ec = 0x523f67f5;
      local_4e8 = 0x3fed8644;
      local_4e4 = 0x6d549731;
      local_4e0 = 0x3feec137;
      local_4dc = 0x7079e59f;
      local_4d8 = 0x3ff1d677;
      local_4d4 = 0xc38b04ab;
      local_4d0 = 0x3ff75f99;
      local_4cc = 0xd81adea9;
      local_4c8 = 0x3ffec12a;
      local_4c4 = &DAT_0807357e;
      local_4c0 = 0x3ffce8e6;
      local_4bc = 0x5475a31a;
      local_4b8 = 0x3ffec135;
      local_4b4 = 0xcd5f99c4;
      local_4b0 = 0x4006c201;
      local_4ac = 0x9e6eeb70;
      local_4a8 = 0x400710ea;
      local_4a4 = 0xd306a2b1;
      local_4a0 = 0x3ffffc30;
      local_49c = 0xcc78e9f7;
      local_498 = 0x40022540;
      local_494 = 0x2e1ef73c;
      local_490 = 0x4007ae39;
      local_48c = 0x8bc169c2;
      local_488 = 0x4002c2be;
      local_484 = 0xff97247;
      local_480 = 0x3ff937e9;
      local_47c = 0xd1782d38;
      local_478 = 0x3ffb1057;
      local_474 = 0xf2cf95d5;
      local_470 = 0x3ff9383c;
      local_46c = 0x50092ccf;
      local_468 = 0x3ffc4b53;
      local_464 = 0x5475a31a;
      local_460 = 0x3ffec135;
      local_45c = 0xcd0bb6ed;
      local_458 = 0x3ff89a75;
      local_454 = 0x8e8a71de;
      local_450 = 0x3ffa72e4;
      local_44c = 0xd306a2b1;
      local_448 = 0x3ffffc30;
      local_444 = 0x3996fa83;
      local_440 = 0x4001d65d;
      local_43c = 0x8bc169c2;
      local_438 = 0x4002c2be;
      local_434 = 0x1b71758e;
      local_430 = 0x4003600d;
      local_42c = 0xd306a2b1;
      local_428 = 0x3ffffc30;
      local_424 = 0x4b5dcc64;
      local_420 = 0x400187c8;
      local_41c = 0x9a5657fb;
      local_418 = 0x4002c294;
      local_414 = 0xcc78e9f7;
      local_410 = 0x40022540;
      local_40c = 0x9c8c9321;
      local_408 = 0x4003fd85;
      local_404 = 0x1b71758e;
      local_400 = 0x4003600d;
      local_3fc = 0xac1d29dc;
      local_3f8 = 0x400273ff;
      local_3f4 = 0xd306a2b1;
      local_3f0 = 0x3ffffc30;
      local_3ec = 0xd1782d38;
      local_3e8 = 0x3ffb1057;
      local_3e4 = 0xcd0bb6ed;
      local_3e0 = 0x3ff89a75;
      local_3dc = 0xea9e6eeb;
      local_3d8 = 0x40009b90;
      local_3d4 = 0x3996fa83;
      local_3d0 = 0x4001d65d;
      local_3cc = 0x92f6e829;
      local_3c8 = 0x3ffce8c6;
      local_3c4 = 0xea9e6eeb;
      local_3c0 = 0x40009b90;
      local_3bc = 0x1187e7c0;
      local_3b8 = 0x3ffe23c2;
      local_3b4 = 0xcf41f213;
      local_3b0 = 0x3ff9d566;
      local_3ac = 0x5a9a8049;
      local_3a8 = 0x3ff9d6b6;
      local_3a4 = 0x8ac5c140;
      local_3a0 = 0x3ff44c1a;
      local_39c = 0x86983516;
      local_398 = 0x3ff623e1;
      local_394 = 0xbeb5b2d5;
      local_390 = 0x3ff4e848;
      local_38c = 0x94ff0026;
      local_388 = 0x3fec512a;
      local_384 = 0x52934acb;
      local_380 = 0x3fe26dd0;
      local_37c = 0xc2f837b5;
      local_378 = 0x3fe62a64;
      local_374 = 0xb6c3760c;
      local_370 = 0x3ff09945;
      local_36c = 0xe3ffef39;
      local_368 = 0x3fed8984;
      local_364 = 0x60fa15db;
      local_360 = 0x3fe89b19;
      local_35c = 0x1416377a;
      local_358 = 0x3fe4e506;
      local_354 = 0x3ff25e57;
      local_350 = 0x3fe13bf9;
      local_34c = 0x60fa15db;
      local_348 = 0x3fe89b19;
      local_344 = 0x60fa15db;
      local_340 = 0x3fe89b19;
      local_33c = 0x3925bb8;
      local_338 = 0x3fe13576;
      local_334 = 0x50763a19;
      local_330 = 0x3fe4eb89;
      local_32c = 0xc5154867;
      local_328 = 0x3fe3acab;
      local_324 = 0x481b21c4;
      local_320 = 0x3fd89b17;
      local_31c = 0x5edd0529;
      local_318 = 0x3fdb18d2;
      local_314 = 0xc5154867;
      local_310 = 0x3fd3acab;
      local_30c = 0x7e132b56;
      local_308 = 0x3fc39fa9;
      local_304 = 0x481b21c4;
      local_300 = 0x3fc89b17;
      local_2fc = 0xc176577;
      local_2f8 = 0x3fc3b9ae;
      local_2f4 = 0xc176577;
      local_2f0 = 0x3fc3b9ae;
      local_2ec = 0x841ede12;
      local_2e8 = 0x3fcd7c80;
      local_2e4 = 0xc5154867;
      local_2e0 = 0x3fd3acab;
      local_2dc = 0x12231833;
      local_2d8 = 0x3fcd9685;
      local_2d4 = 0x841ede12;
      local_2d0 = 0x3fbd7c80;
      local_2cc = 0xb9968f23;
      local_2c8 = 0x3fb3b9af;
      local_2c4 = 0x7e132b56;
      local_2c0 = 0x3fc39fa9;
      local_2bc = 0x481b21c4;
      local_2b8 = 0x3fc89b17;
      local_2b4 = 0xb9968f23;
      local_2b0 = 0x3fb3b9af;
      local_2ac = 0xb9968f23;
      local_2a8 = 0x3fb3b9af;
      local_2a4 = 0x841ede12;
      local_2a0 = 0x3fbd7c80;
      local_29c = 0x841ede12;
      local_298 = 0x3fcd7c80;
      local_294 = 0x481b21c4;
      local_290 = 0x3fc89b17;
      local_28c = 0xb9968f23;
      local_288 = 0x3fb3b9af;
      local_284 = 0xb9968f23;
      local_280 = 0x3fb3b9af;
      local_27c = 0xb9968f23;
      local_278 = 0x3fb3b9af;
      local_274 = 0xb9968f23;
      local_270 = 0x3fb3b9af;
      local_26c = 0xde1c8069;
      local_268 = 0x3fa3edbd;
      local_264 = 0x95109ddd;
      local_260 = 0x3fa385a1;
      local_25c = 0x95109ddd;
      local_258 = 0x3fa385a1;
      local_254 = 0xde1c8069;
      local_250 = 0x3fa3edbd;
      local_24c = 0x95109ddd;
      local_248 = 0x3fa385a1;
      local_244 = 0xde1c8069;
      local_240 = 0x3fa3edbd;
      local_23c = 0x95109ddd;
      local_238 = 0x3fb385a1;
      local_234 = 0xb9968f23;
      local_230 = 0x3fb3b9af;
      local_22c = 0xde1c8069;
      local_228 = 0x3fa3edbd;
      local_224 = 0x95109ddd;
      local_220 = 0x3fa385a1;
      local_21c = 0x95109ddd;
      local_218 = 0x3fa385a1;
      local_214 = 0xde1c8069;
      local_210 = 0x3fa3edbd;
      local_20c = 0xeb851eb8;
      local_208 = 0x3f9eb851;
      local_204 = 0xeb851eb8;
      local_200 = 0x3f9eb851;
      local_1fc = 0xeb851eb8;
      local_1f8 = 0x3f9eb851;
      local_1f4 = 0x95109ddd;
      local_1f0 = 0x3fa385a1;
      local_1ec = 0xde1c8069;
      local_1e8 = 0x3fa3edbd;
      local_1e4 = 0x95109ddd;
      local_1e0 = 0x3fa385a1;
      local_1dc = 0xb9968f23;
      local_1d8 = 0x3fb3b9af;
      local_1d4 = 0x95109ddd;
      local_1d0 = 0x3fa385a1;
      local_1cc = 0xeb851eb8;
      local_1c8 = 0x3f9eb851;
      local_1c4 = 0xeb851eb8;
      local_1c0 = 0x3f9eb851;
      local_1bc = 0xde1c8069;
      local_1b8 = 0x3fa3edbd;
      local_1b4 = 0x95109ddd;
      local_1b0 = 0x3fa385a1;
      local_1ac = 0xeb851eb8;
      local_1a8 = 0x3f9eb851;
      local_1a4 = 0xeb851eb8;
      local_1a0 = 0x3f9eb851;
      local_19c = 0xeb851eb8;
      local_198 = 0x3f9eb851;
      local_194 = 0xeb851eb8;
      local_190 = 0x3f9eb851;
      local_18c = 0xeb851eb8;
      local_188 = 0x3f9eb851;
      local_184 = 0xeb851eb8;
      local_180 = 0x3f9eb851;
      local_17c = 0xeb851eb8;
      local_178 = 0x3f9eb851;
      local_174 = 0xeb851eb8;
      local_170 = 0x3f9eb851;
      local_16c = 0xeb851eb8;
      local_168 = 0x3f9eb851;
      local_164 = 0xeb851eb8;
      local_160 = 0x3f9eb851;
      local_15c = 0xeb851eb8;
      local_158 = 0x3f9eb851;
      local_154 = 0xeb851eb8;
      local_150 = 0x3f9eb851;
      local_14c = 0xeb851eb8;
      local_148 = 0x3f9eb851;
      local_144 = 0xeb851eb8;
      local_140 = 0x3f9eb851;
      local_13c = 0xeb851eb8;
      local_138 = 0x3f9eb851;
      local_134 = 0xeb851eb8;
      local_130 = 0x3f9eb851;
      local_12c = 0xeb851eb8;
      local_128 = 0x3f9eb851;
      local_124 = 0xeb851eb8;
      local_120 = 0x3f9eb851;
      local_11c = 0xeb851eb8;
      local_118 = 0x3f9eb851;
      local_114 = 0xeb851eb8;
      local_110 = 0x3f9eb851;
      local_10c = 0xeb851eb8;
      local_108 = 0x3f9eb851;
      local_104 = 0xeb851eb8;
      local_100 = 0x3f9eb851;
      local_fc = 0xeb851eb8;
      local_f8 = 0x3f9eb851;
      local_f4 = 0xeb851eb8;
      local_f0 = 0x3f9eb851;
      local_ec = 0xeb851eb8;
      local_e8 = 0x3f9eb851;
      local_e4 = 0xeb851eb8;
      local_e0 = 0x3f9eb851;
      local_dc = 0xeb851eb8;
      local_d8 = 0x3f9eb851;
      local_d4 = 0xeb851eb8;
      local_d0 = 0x3f9eb851;
      local_cc = 0xeb851eb8;
      local_c8 = 0x3f9eb851;
      local_c4 = 0xeb851eb8;
      local_c0 = 0x3f9eb851;
      local_bc = 0xeb851eb8;
      local_b8 = 0x3f9eb851;
      local_b4 = 0xeb851eb8;
      local_b0 = 0x3f9eb851;
      local_ac = 0xeb851eb8;
      local_a8 = 0x3f9eb851;
      local_a4 = 0xeb851eb8;
      local_a0 = 0x3f9eb851;
      local_9c = 0xeb851eb8;
      local_98 = 0x3f9eb851;
      local_94 = 0xeb851eb8;
      local_90 = 0x3f9eb851;
      local_8c = 0xeb851eb8;
      local_88 = 0x3f9eb851;
      local_84 = 0xeb851eb8;
      local_80 = 0x3f9eb851;
      local_7c = 0xeb851eb8;
      local_78 = 0x3f9eb851;
      local_74 = 0xeb851eb8;
      local_70 = 0x3f9eb851;
      local_6c = 0xeb851eb8;
      local_68 = 0x3f9eb851;
      local_64 = 0xeb851eb8;
      local_60 = 0x3f9eb851;
      local_5c = 0xeb851eb8;
      local_58 = 0x3f9eb851;
      local_54 = 0xeb851eb8;
      local_50 = 0x3f9eb851;
      local_4c = 0xeb851eb8;
      local_48 = 0x3f9eb851;
      local_44 = 0xeb851eb8;
      local_40 = 0x3f9eb851;
      local_3c = 0xeb851eb8;
      local_38 = 0x3f9eb851;
      local_34 = 0xeb851eb8;
      local_30 = 0x3f9eb851;
      goto LAB_0805ca8e;
    }
    local_66c._0_4_ = 0;
    local_66c._4_4_ = 0;
    local_664 = 0;
    local_660 = 0;
    local_65c = 0;
    local_658 = 0;
    local_654 = 0;
    local_650 = 0;
    local_64c = 0;
    local_648 = 0;
    local_644 = 0;
    local_640 = 0;
    local_63c = 0;
    local_638 = 0;
    local_634 = 0;
    local_630 = 0;
    local_62c = 0;
    local_628 = 0;
    local_624 = 0;
    local_620 = 0;
    local_61c = 0;
    local_618 = 0;
    local_614 = 0;
    local_610 = 0;
    local_60c = 0;
    local_608 = 0;
    local_604 = 0;
    local_600 = 0;
    local_5fc = 0;
    local_5f8 = 0;
    local_5f4 = 0;
    local_5f0 = 0;
    local_5ec = 0;
    local_5e8 = 0;
    local_5e4 = 0;
    local_5e0 = 0;
    local_5dc = 0;
    local_5d8 = 0;
    local_5d4 = 0;
    local_5d0 = 0;
    local_5cc = 0;
    local_5c8 = 0;
    local_5c4 = 0;
    local_5c0 = 0;
    local_5bc = 0;
    local_5b8 = 0;
    local_5b4 = 0;
    local_5b0 = 0;
    local_5ac = 0;
    local_5a8 = 0;
    local_5a4 = 0;
    local_5a0 = 0;
    local_59c = 0;
    local_598 = 0;
    local_594 = 0;
    local_590 = 0;
    local_58c = 0;
    local_588 = 0;
    local_584 = 0;
    local_580 = 0;
    local_57c = 0;
    local_578 = 0;
    local_574 = 0;
    local_570 = 0;
    local_56c = 0;
    local_568 = 0;
    local_564 = 0;
    local_560 = 0;
    local_55c = 0;
    local_558 = 0;
    local_554 = 0;
    local_550 = 0;
    local_54c = 0;
    local_548 = 0;
    local_544 = 0;
    local_540 = 0;
    local_53c = 0;
    local_538 = 0;
    local_534 = 0;
    local_530 = 0;
    local_52c = 0;
    local_528 = 0;
    local_524 = 0;
    local_520 = 0;
    local_51c = 0;
    local_518 = 0;
    local_514 = 0;
    local_510 = 0;
    local_50c = 0;
    local_508 = 0;
    local_504 = 0;
    local_500 = 0;
    local_4fc = 0;
    local_4f8 = 0;
    local_4f4 = 0;
    local_4f0 = 0;
    local_4ec = 0;
    local_4e8 = 0;
    local_4e4 = 0;
    local_4e0 = 0;
    local_4dc = 0;
    local_4d8 = 0;
    local_4d4 = 0;
    local_4d0 = 0;
    local_4cc = 0;
    local_4c8 = 0;
    local_4c4 = (undefined *)0x0;
    local_4c0 = 0;
    local_4bc = 0;
    local_4b8 = 0;
    local_4b4 = 0;
    local_4b0 = 0;
    local_4ac = 0;
    local_4a8 = 0;
    local_4a4 = 0;
    local_4a0 = 0;
    local_49c = 0;
    local_498 = 0;
    local_494 = 0;
    local_490 = 0;
    local_48c = 0;
    local_488 = 0;
    local_484 = 0;
    local_480 = 0;
    local_47c = 0;
    local_478 = 0;
    local_474 = 0;
    local_470 = 0;
    local_46c = 0;
    local_468 = 0;
    local_464 = 0;
    local_460 = 0;
    local_45c = 0x3c2dadb8;
    local_458 = 0x3f93152f;
    local_454 = 0x3542d7ec;
    local_450 = 0x3fac9fca;
    local_44c = 0xd8e6b683;
    local_448 = 0x3fb0b28b;
    local_444 = 0xd8e6b683;
    local_440 = 0x3fb0b28b;
    local_43c = 0x66376c7e;
    local_438 = 0x3fb7da7e;
    local_434 = 0xc100e6b0;
    local_430 = 0x3fba3d1c;
    local_42c = 0xda448494;
    local_428 = 0x3fbc9fc6;
    local_424 = 0x62131a8f;
    local_420 = 0x3fc6a92e;
    local_41c = 0x311e85fd;
    local_418 = 0x3fcb6e7a;
    local_414 = 0x62131a8f;
    local_410 = 0x3fc6a92e;
    local_40c = 0x48cf7caa;
    local_408 = 0x3fc44684;
    local_404 = 0x311e85fd;
    local_400 = 0x3fcb6e7a;
    local_3fc = 0x14f8b6;
    local_3f8 = 0x3fd019e3;
    local_3f4 = 0x17dae819;
    local_3f0 = 0x3fc90bd0;
    local_3ec = 0x55714b9d;
    local_3e8 = 0x3fc577d9;
    local_3e4 = 0x62131a8f;
    local_3e0 = 0x3fc6a92e;
    local_3dc = 0xf3882279;
    local_3d8 = 0x3fbf0270;
    local_3d4 = 0x66376c7e;
    local_3d0 = 0x3fb7da7e;
    local_3cc = 0x2f8bdec6;
    local_3c8 = 0x3fc1e3da;
    local_3c4 = 0x3c2dadb8;
    local_3c0 = 0x3fc3152f;
    local_3bc = 0xda448494;
    local_3b8 = 0x3fbc9fc6;
    local_3b4 = 0xe9acd764;
    local_3b0 = 0x3fb31530;
    local_3ac = 0xd8e6b683;
    local_3a8 = 0x3fb0b28b;
    local_3a4 = 0xe9acd764;
    local_3a0 = 0x3fb31530;
    local_39c = 0xd8e6b683;
    local_398 = 0x3fb0b28b;
    local_394 = 0xb8b842d2;
    local_390 = 0x3fa7da7c;
    local_38c = 0xb8b842d2;
    local_388 = 0x3fa7da7c;
    local_384 = 0xd8e6b683;
    local_380 = 0x3fb0b28b;
    local_37c = 0xd8e6b683;
    local_378 = 0x3fb0b28b;
    local_374 = 0x3542d7ec;
    local_370 = 0x3fac9fca;
    local_36c = 0x972c0110;
    local_368 = 0x3fa31532;
    local_364 = 0xeb5f89fe;
    local_360 = 0x3f831531;
    local_35c = 0x3542d7ec;
    local_358 = 0x3fac9fca;
    local_354 = 0x3542d7ec;
    local_350 = 0x3fac9fca;
    local_34c = 0x3542d7ec;
    local_348 = 0x3fac9fca;
    local_344 = 0x8665e02f;
    local_340 = 0x3fc0b28d;
    local_33c = 0x2f8bdec6;
    local_338 = 0x3fc1e3da;
    local_334 = 0x3c2dadb8;
    local_330 = 0x3fc3152f;
    local_32c = 0x3c2dadb8;
    local_328 = 0x3fc3152f;
    local_324 = 0x55714b9d;
    local_320 = 0x3fc577d9;
    local_31c = 0x247cb70b;
    local_318 = 0x3fca3d25;
    local_314 = 0xb391926;
    local_310 = 0x3fc7da7b;
    local_30c = 0x48cf7caa;
    local_308 = 0x3fc44684;
    local_304 = 0xda448494;
    local_300 = 0x3fbc9fc6;
    local_2fc = 0xc100e6b0;
    local_2f8 = 0x3fba3d1c;
    local_2f4 = 0x2f8bdec6;
    local_2f0 = 0x3fc1e3da;
    local_2ec = 0x55714b9d;
    local_2e8 = 0x3fc577d9;
    local_2e4 = 0x247cb70b;
    local_2e0 = 0x3fca3d25;
    local_2dc = 0x247cb70b;
    local_2d8 = 0x3fca3d25;
    local_2d4 = 0xb391926;
    local_2d0 = 0x3fc7da7b;
    local_2cc = 0xe6e65387;
    local_2c8 = 0x3fcdd11b;
    local_2c4 = 0xe79aae6d;
    local_2c0 = 0x3fd27c88;
    local_2bc = 0xf3882279;
    local_2b8 = 0x3fcf0270;
    local_2b4 = 0xf3882279;
    local_2b0 = 0x3fcf0270;
    local_2ac = 0x9e2bcf92;
    local_2a8 = 0x3fd9a47a;
    local_2a4 = 0x6d86ec18;
    local_2a0 = 0x3fe0b28b;
    local_29c = 0xa4723ab0;
    local_298 = 0x3fe23033;
    local_294 = 0x8bf7f067;
    local_290 = 0x3fe492d9;
    local_28c = 0xc2e33eff;
    local_288 = 0x3fe61081;
    local_284 = 0x24180d3d;
    local_280 = 0x3fe7da7d;
    local_27c = 0xa4228998;
    local_278 = 0x3fefe76e;
    local_274 = 0x55714b9d;
    local_270 = 0x3ff577d9;
    local_26c = 0xc8754f37;
    local_268 = 0x3ff9f0cd;
    local_264 = 0x7f23cc8e;
    local_260 = 0x40023030;
    local_25c = 0xbb05faec;
    local_258 = 0x400b5b61;
    local_254 = 0xe22e5de1;
    local_250 = 0x4013913b;
    local_24c = 0x3a53b8e5;
    local_248 = 0x401adf58;
    local_244 = 0x538ef34d;
    local_240 = 0x40218474;
    local_23c = 0xbac710cb;
    local_238 = 0x4025cdb8;
    local_234 = 0x4dd2f1aa;
    local_230 = 0x40283062;
    local_22c = 0x154c985f;
    local_228 = 0x4026ca8c;
    local_224 = 0x3996fa83;
    local_220 = 0x4022565d;
    local_21c = 0xeef5ec81;
    local_218 = 0x4019b78f;
    local_214 = 0x9c23b795;
    local_210 = 0x4010bc16;
    local_20c = 0x62e09fe8;
    local_208 = 0x40040d45;
    local_204 = 0x7a8d64d8;
    local_200 = 0x3ff44688;
    local_1fc = 0xcf206424;
    local_1f8 = 0x3fe4df2e;
    local_1f4 = 0x85b18549;
    local_1f0 = 0x3fdc0720;
    local_1ec = 0x311e85fd;
    local_1e8 = 0x3fcb6e7a;
    local_1e4 = 0x3542d7ec;
    local_1e0 = 0x3fac9fca;
    local_1dc = 0x3c2dadb8;
    local_1d8 = 0x3f93152f;
    local_1d4 = 0x3c2dadb8;
    local_1d0 = 0x3f93152f;
    local_1cc = 0x972c0110;
    local_1c8 = 0x3fa31532;
    local_1c4 = 0x3c2dadb8;
    local_1c0 = 0x3f93152f;
    local_1bc = 0x3c2dadb8;
    local_1b8 = 0x3f93152f;
    local_1b4 = 0x3c2dadb8;
    local_1b0 = 0x3f93152f;
    local_1ac = 0x3c2dadb8;
    local_1a8 = 0x3f93152f;
    local_1a4 = 0x3c2dadb8;
    local_1a0 = 0x3f93152f;
    local_19c = 0x3c2dadb8;
    local_198 = 0x3f93152f;
    local_194 = 0x3c2dadb8;
    local_190 = 0x3f93152f;
    local_18c = 0x3c2dadb8;
    local_188 = 0x3f93152f;
    local_184 = 0x3c2dadb8;
    local_180 = 0x3f93152f;
    local_17c = 0x3c2dadb8;
    local_178 = 0x3f93152f;
    local_174 = 0x3c2dadb8;
    local_170 = 0x3f93152f;
    local_16c = 0x3c2dadb8;
    local_168 = 0x3f93152f;
    local_164 = 0x3c2dadb8;
    local_160 = 0x3f93152f;
    local_15c = 0x3c2dadb8;
    local_158 = 0x3f93152f;
    local_154 = 0x3c2dadb8;
    local_150 = 0x3f93152f;
    local_14c = 0x3c2dadb8;
    local_148 = 0x3f93152f;
    local_144 = 0x3c2dadb8;
    local_140 = 0x3f93152f;
    local_13c = 0x3c2dadb8;
    local_138 = 0x3f93152f;
    local_134 = 0x3c2dadb8;
    local_130 = 0x3f93152f;
    local_12c = 0x3c2dadb8;
    local_128 = 0x3f93152f;
    local_124 = 0x3c2dadb8;
    local_120 = 0x3f93152f;
    local_11c = 0x3c2dadb8;
    local_118 = 0x3f93152f;
    local_114 = 0x3c2dadb8;
    local_110 = 0x3f93152f;
    local_10c = 0x3c2dadb8;
    local_108 = 0x3f93152f;
    local_104 = 0x3c2dadb8;
    local_100 = 0x3f93152f;
    local_fc = 0x3c2dadb8;
    local_f8 = 0x3f93152f;
    local_f4 = 0x3c2dadb8;
    local_f0 = 0x3f93152f;
    local_ec = 0x3c2dadb8;
    local_e8 = 0x3f93152f;
    local_e4 = 0x3c2dadb8;
    local_e0 = 0x3f93152f;
    local_dc = 0x3c2dadb8;
    local_d8 = 0x3f93152f;
    local_d4 = 0x3c2dadb8;
    local_d0 = 0x3f93152f;
    local_cc = 0x3c2dadb8;
    local_c8 = 0x3f93152f;
    local_c4 = 0x3c2dadb8;
    local_c0 = 0x3f93152f;
    local_bc = 0x3c2dadb8;
    local_b8 = 0x3f93152f;
    local_b4 = 0x3c2dadb8;
    local_b0 = 0x3f93152f;
    local_ac = 0x3c2dadb8;
    local_a8 = 0x3f93152f;
    local_a4 = 0x3c2dadb8;
    local_a0 = 0x3f93152f;
    local_9c = 0x3c2dadb8;
    local_98 = 0x3f93152f;
    local_94 = 0x3c2dadb8;
    local_90 = 0x3f93152f;
    local_8c = 0x3c2dadb8;
    local_88 = 0x3f93152f;
    local_84 = 0x3c2dadb8;
    local_80 = 0x3f93152f;
    local_7c = 0x3c2dadb8;
    local_78 = 0x3f93152f;
    local_74 = 0x3c2dadb8;
    local_70 = 0x3f93152f;
    local_6c = 0x3c2dadb8;
    local_68 = 0x3f93152f;
    local_64 = 0x3c2dadb8;
    local_60 = 0x3f93152f;
    local_5c = 0x3c2dadb8;
    local_58 = 0x3f93152f;
    local_54 = 0x3c2dadb8;
    local_50 = 0x3f93152f;
    local_4c = 0x3c2dadb8;
    local_48 = 0x3f93152f;
    local_44 = 0x3c2dadb8;
    local_40 = 0x3f93152f;
    local_3c = 0x3c2dadb8;
    local_38 = 0x3f93152f;
    local_34 = 0x3c2dadb8;
    local_30 = 0x3f93152f;
  }
LAB_0805ca8e:
  local_670 = (int)ROUND((_DAT_0805eb90 * ((double)CONCAT44(param_2,param_1) + 1.0)) / _DAT_0805eb98
                        );
  if (local_670 < 0) {
    local_670 = 0;
  }
  if (200 < local_670) {
    local_670 = 200;
  }
  return (longdouble)(double)(&local_66c)[local_670];
}


/* ==== FUN_0805cb14 @ 0805cb14 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4
FUN_0805cb14(undefined4 param_1,undefined4 param_2,undefined4 *param_3,double *param_4,
            undefined4 param_5,double *param_6,double *param_7,double *param_8)

{
  double dVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  longdouble lVar5;
  double local_4c;
  double local_3c;
  
  lVar5 = (longdouble)FUN_08054e44(param_1,param_2,param_5);
  dVar1 = (double)lVar5;
  lVar5 = (longdouble)FUN_08058cac(param_1,param_2,param_5);
  dVar2 = (double)lVar5;
  *param_7 = dVar1;
  *param_6 = dVar2;
  dVar3 = dVar1 / (dVar1 + dVar2);
  dVar4 = dVar2 / (dVar1 + dVar2);
  *param_8 = ((dVar1 + dVar1) - dVar2) / (dVar1 + dVar1 + dVar2);
  if (1.0 < *param_8) {
    local_3c = 1.0;
  }
  else {
    local_3c = *param_8;
  }
  *param_8 = local_3c;
  dVar1 = *param_8;
  if ((byte)(dVar1 < _DAT_0805eba0 |
             (byte)((ushort)((ushort)(NAN(dVar1) || NAN(_DAT_0805eba0)) << 10) >> 8) |
            (byte)((ushort)((ushort)(dVar1 == _DAT_0805eba0) << 0xe) >> 8)) == 1) {
    local_4c = _DAT_0805eba0;
  }
  else {
    local_4c = *param_8;
  }
  *param_8 = local_4c;
  if (dVar4 / _DAT_0805eba8 < dVar3) {
    *param_3 = 1;
    *param_4 = dVar3;
  }
  else {
    *param_3 = 0;
    *param_4 = dVar4;
  }
  return *param_3;
}


/* ==== FUN_0805cc70 @ 0805cc70 ==== */

longdouble FUN_0805cc70(int param_1,int param_2,int param_3)

{
  double *pdVar1;
  double local_24;
  int local_18;
  double local_c;
  
  local_c = 0.0;
  for (local_18 = param_2; local_18 < param_3; local_18 = local_18 + 1) {
    pdVar1 = (double *)(param_1 + (local_18 * 200 + param_2) * 8);
    if (local_c < ABS(*pdVar1)) {
      local_24 = ABS(*pdVar1);
    }
    else {
      local_24 = local_c;
    }
    local_c = local_24;
  }
  return (longdouble)local_c;
}


/* ==== FUN_0805cd10 @ 0805cd10 ==== */

longdouble FUN_0805cd10(int param_1,int param_2,int param_3)

{
  double *pdVar1;
  double dVar2;
  int local_18;
  double local_c;
  
  local_c = 0.0;
  for (local_18 = param_2; local_18 < param_3; local_18 = local_18 + 1) {
    pdVar1 = (double *)(param_1 + (local_18 * 200 + param_2) * 8);
    local_c = local_c + *pdVar1 * *pdVar1;
  }
  dVar2 = sqrt(local_c);
  return (longdouble)dVar2;
}


/* ==== FUN_0805cd9c @ 0805cd9c ==== */

longdouble FUN_0805cd9c(int param_1,int param_2,int param_3,int param_4)

{
  int local_18;
  double local_14;
  
  local_14 = 0.0;
  for (local_18 = param_2; local_18 < param_3; local_18 = local_18 + 1) {
    local_14 = local_14 +
               *(double *)(param_1 + (local_18 * 200 + param_2) * 8) *
               *(double *)(param_1 + (local_18 * 200 + param_4) * 8);
  }
  return (longdouble)local_14;
}


/* ==== FUN_0805ce20 @ 0805ce20 ==== */

undefined4 FUN_0805ce20(int param_1,int param_2,int param_3,int param_4)

{
  double dVar1;
  undefined4 uVar2;
  longdouble lVar3;
  double local_4c;
  int local_24;
  int local_20;
  int local_1c;
  undefined4 local_18;
  
  local_18 = 0;
  for (local_24 = 0; local_24 < param_4 + -1; local_24 = local_24 + 1) {
    lVar3 = (longdouble)FUN_0805cc70(param_1,local_24,param_4);
    dVar1 = (double)lVar3;
    local_20 = local_24;
    if ((byte)((dVar1 < 0.0 | (byte)((ushort)((ushort)NAN(dVar1) << 10) >> 8) |
               (byte)((ushort)((ushort)(dVar1 == 0.0) << 0xe) >> 8)) - 1) < 0x40) {
      *(undefined4 *)(param_2 + local_24 * 8) = 0;
      *(undefined4 *)(param_2 + 4 + local_24 * 8) = 0;
      *(undefined4 *)(param_3 + local_24 * 8) = 0;
      *(undefined4 *)(param_3 + 4 + local_24 * 8) = 0;
      local_18 = 0xffffffff;
    }
    else {
      for (local_1c = local_24; local_1c < param_4; local_1c = local_1c + 1) {
        *(double *)(param_1 + (local_1c * 200 + local_24) * 8) =
             *(double *)(param_1 + (local_1c * 200 + local_24) * 8) / dVar1;
      }
      lVar3 = (longdouble)FUN_0805cd10(param_1,local_24,param_4);
      local_4c = (double)lVar3;
      if (*(double *)(param_1 + local_24 * 0x648) <= 0.0) {
        local_4c = -local_4c;
      }
      *(double *)(param_1 + local_24 * 0x648) = *(double *)(param_1 + local_24 * 0x648) + local_4c;
      *(double *)(param_2 + local_24 * 8) = local_4c * *(double *)(param_1 + local_24 * 0x648);
      *(double *)(param_3 + local_24 * 8) = -dVar1 * local_4c;
    }
    while (local_20 = local_20 + 1, local_20 < param_4) {
      lVar3 = (longdouble)FUN_0805cd9c(param_1,local_24,param_4,local_20);
      dVar1 = *(double *)(param_2 + local_24 * 8);
      for (local_1c = local_24; local_1c < param_4; local_1c = local_1c + 1) {
        *(double *)(param_1 + (local_1c * 200 + local_20) * 8) =
             *(double *)(param_1 + (local_1c * 200 + local_20) * 8) -
             (double)(lVar3 / (longdouble)dVar1) *
             *(double *)(param_1 + (local_1c * 200 + local_24) * 8);
      }
    }
  }
  dVar1 = *(double *)(param_4 * 0x648 + param_1 + -0x648);
  if ((byte)((dVar1 < 0.0 | (byte)((ushort)((ushort)NAN(dVar1) << 10) >> 8) |
             (byte)((ushort)((ushort)(dVar1 == 0.0) << 0xe) >> 8)) - 1) < 0x40) {
    local_18 = 0xffffffff;
  }
  param_3 = param_4 * 8 + param_3;
  param_1 = param_4 * 0x648 + param_1;
  uVar2 = *(undefined4 *)(param_1 + -0x644);
  *(undefined4 *)(param_3 + -8) = *(undefined4 *)(param_1 + -0x648);
  *(undefined4 *)(param_3 + -4) = uVar2;
  return local_18;
}


/* ==== FUN_0805d180 @ 0805d180 ==== */

longdouble FUN_0805d180(int param_1,int param_2,int param_3,int param_4)

{
  double local_1c;
  int local_10;
  
  local_1c = 0.0;
  local_10 = param_4;
  while (local_10 = local_10 + 1, local_10 < param_3) {
    local_1c = local_1c +
               *(double *)(param_1 + (param_4 * 200 + local_10) * 8) *
               *(double *)(param_2 + local_10 * 8);
  }
  return (longdouble)local_1c;
}


/* ==== FUN_0805d200 @ 0805d200 ==== */

void FUN_0805d200(undefined4 param_1,int param_2,int param_3,int param_4)

{
  longdouble lVar1;
  int local_18;
  
  *(double *)(param_4 * 8 + param_3 + -8) =
       *(double *)(param_4 * 8 + param_3 + -8) / *(double *)(param_4 * 8 + param_2 + -8);
  for (local_18 = param_4 + -2; -1 < local_18; local_18 = local_18 + -1) {
    lVar1 = (longdouble)FUN_0805d180(param_1,param_3,param_4,local_18);
    *(double *)(param_3 + local_18 * 8) =
         (*(double *)(param_3 + local_18 * 8) - (double)lVar1) / *(double *)(param_2 + local_18 * 8)
    ;
  }
  return;
}


/* ==== FUN_0805d2a4 @ 0805d2a4 ==== */

longdouble FUN_0805d2a4(int param_1,int param_2,int param_3,int param_4)

{
  double local_1c;
  int local_10;
  
  local_1c = 0.0;
  for (local_10 = param_4; local_10 < param_3; local_10 = local_10 + 1) {
    local_1c = local_1c +
               *(double *)(param_1 + (local_10 * 200 + param_4) * 8) *
               *(double *)(param_2 + local_10 * 8);
  }
  return (longdouble)local_1c;
}


/* ==== FUN_0805d324 @ 0805d324 ==== */

void FUN_0805d324(int param_1,int param_2,undefined4 param_3,int param_4,int param_5)

{
  double dVar1;
  longdouble lVar2;
  int local_1c;
  int local_18;
  
  for (local_18 = 0; local_18 < param_5 + -1; local_18 = local_18 + 1) {
    lVar2 = (longdouble)FUN_0805d2a4(param_1,param_4,param_5,local_18);
    dVar1 = *(double *)(param_2 + local_18 * 8);
    for (local_1c = local_18; local_1c < param_5; local_1c = local_1c + 1) {
      *(double *)(param_4 + local_1c * 8) =
           *(double *)(param_4 + local_1c * 8) -
           (double)(lVar2 / (longdouble)dVar1) *
           *(double *)(param_1 + (local_1c * 200 + local_18) * 8);
    }
  }
  FUN_0805d200(param_1,param_3,param_4,param_5);
  return;
}


/* ==== FUN_0805d3e4 @ 0805d3e4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0805d3e4(int param_1,int param_2,int param_3)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  uint uVar13;
  uint uVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  int local_1e4;
  int local_1e0;
  undefined8 local_1dc;
  undefined8 local_1d4;
  undefined8 local_1b4;
  undefined8 local_1ac;
  double dStack_104;
  undefined8 local_fc;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  uint local_38;
  int local_34;
  int local_30;
  int local_2c;
  uint local_28;
  uint local_24;
  int local_20;
  
  for (local_28 = 0; 1 << ((byte)local_28 & 0x1f) < param_2; local_28 = local_28 + 1) {
  }
  local_28 = local_28 & 1;
  uVar14 = param_2 * param_3;
  local_24 = 0;
  for (local_20 = param_3; local_38 = uVar14, local_20 < (int)uVar14; local_20 = local_20 + param_3)
  {
    do {
      local_38 = (int)local_38 >> 1;
      local_24 = local_24 ^ local_38;
    } while ((local_24 & local_38) == 0);
    if ((int)local_24 < local_20) {
      local_1b4 = *(double *)(param_1 + local_20 * 8);
      puVar1 = (undefined4 *)(param_1 + local_24 * 8);
      uVar2 = puVar1[1];
      *(undefined4 *)(param_1 + local_20 * 8) = *puVar1;
      *(undefined4 *)(param_1 + 4 + local_20 * 8) = uVar2;
      local_1b4._4_4_ = (undefined4)((ulonglong)local_1b4 >> 0x20);
      *(undefined4 *)(param_1 + local_24 * 8) = (undefined4)local_1b4;
      *(undefined4 *)(param_1 + 4 + local_24 * 8) = local_1b4._4_4_;
    }
  }
  iVar15 = param_3 << (byte)local_28;
  local_30 = iVar15 * 4;
  local_24 = iVar15 >> 1;
  iVar16 = iVar15 * 8 + param_1;
  iVar17 = iVar15 * 8 + iVar16;
  iVar15 = iVar15 * 8 + iVar17;
  if (local_28 == 0) {
    for (local_20 = 0; local_20 < (int)uVar14; local_20 = local_20 + local_30) {
      dVar3 = *(double *)(param_1 + local_20 * 8) - *(double *)(iVar16 + local_20 * 8);
      local_1b4 = *(double *)(param_1 + local_20 * 8) + *(double *)(iVar16 + local_20 * 8);
      dVar4 = *(double *)(iVar17 + local_20 * 8) - *(double *)(iVar15 + local_20 * 8);
      dVar5 = *(double *)(iVar17 + local_20 * 8) + *(double *)(iVar15 + local_20 * 8);
      *(double *)(iVar17 + local_20 * 8) = local_1b4 - dVar5;
      *(double *)(param_1 + local_20 * 8) = local_1b4 + dVar5;
      *(double *)(iVar15 + local_20 * 8) = dVar3 - dVar4;
      *(double *)(iVar16 + local_20 * 8) = dVar3 + dVar4;
    }
  }
  else {
    for (local_20 = 0; local_20 < (int)uVar14; local_20 = local_20 + local_30) {
      dVar3 = *(double *)(param_1 + local_20 * 8) - *(double *)(param_1 + local_24 * 8);
      dVar4 = *(double *)(param_1 + local_20 * 8) + *(double *)(param_1 + local_24 * 8);
      dVar5 = *(double *)(iVar16 + local_20 * 8) - *(double *)(iVar16 + local_24 * 8);
      dVar6 = *(double *)(iVar16 + local_20 * 8) + *(double *)(iVar16 + local_24 * 8);
      dVar7 = dVar4 - dVar6;
      dVar4 = dVar4 + dVar6;
      local_1b4 = dVar3 - dVar5;
      dVar3 = dVar3 + dVar5;
      dVar5 = *(double *)(iVar17 + local_20 * 8) + *(double *)(iVar17 + local_24 * 8);
      dVar6 = _DAT_0805ebb0 *
              (*(double *)(iVar17 + local_20 * 8) - *(double *)(iVar17 + local_24 * 8));
      *(double *)(iVar17 + local_24 * 8) = dVar3 - dVar6;
      *(double *)(param_1 + local_24 * 8) = dVar3 + dVar6;
      dVar3 = *(double *)(iVar15 + local_20 * 8) + *(double *)(iVar15 + local_24 * 8);
      dVar6 = _DAT_0805ebb0 *
              (*(double *)(iVar15 + local_20 * 8) - *(double *)(iVar15 + local_24 * 8));
      *(double *)(iVar15 + local_24 * 8) = local_1b4 - dVar6;
      *(double *)(iVar16 + local_24 * 8) = local_1b4 + dVar6;
      dVar6 = dVar5 - dVar3;
      dVar5 = dVar5 + dVar3;
      *(double *)(iVar17 + local_20 * 8) = dVar4 - dVar5;
      *(double *)(param_1 + local_20 * 8) = dVar4 + dVar5;
      *(double *)(iVar15 + local_20 * 8) = dVar7 - dVar6;
      *(double *)(iVar16 + local_20 * 8) = dVar7 + dVar6;
      local_24 = local_24 + local_30;
    }
  }
  while (local_30 < (int)uVar14) {
    local_28 = local_28 + 2;
    uVar13 = local_28;
    local_2c = param_3 << ((byte)local_28 & 0x1f);
    local_30 = local_2c * 4;
    local_34 = local_2c >> 1;
    local_3c = local_2c * 8 + param_1;
    local_40 = local_2c * 8 + local_3c;
    local_44 = local_2c * 8 + local_40;
    local_24 = local_2c >> 1;
    for (local_20 = 0; local_20 < (int)uVar14; local_20 = local_20 + local_30) {
      dVar3 = *(double *)(param_1 + local_20 * 8) - *(double *)(local_3c + local_20 * 8);
      dVar4 = *(double *)(param_1 + local_20 * 8) + *(double *)(local_3c + local_20 * 8);
      dVar5 = *(double *)(local_40 + local_20 * 8) - *(double *)(local_44 + local_20 * 8);
      dVar6 = *(double *)(local_40 + local_20 * 8) + *(double *)(local_44 + local_20 * 8);
      *(double *)(local_40 + local_20 * 8) = dVar4 - dVar6;
      *(double *)(param_1 + local_20 * 8) = dVar4 + dVar6;
      *(double *)(local_44 + local_20 * 8) = dVar3 - dVar5;
      *(double *)(local_3c + local_20 * 8) = dVar3 + dVar5;
      dVar3 = *(double *)(param_1 + local_24 * 8) - *(double *)(local_3c + local_24 * 8);
      dVar4 = *(double *)(param_1 + local_24 * 8) + *(double *)(local_3c + local_24 * 8);
      local_1b4 = _DAT_0805ebb0 * *(double *)(local_44 + local_24 * 8);
      dVar5 = _DAT_0805ebb0 * *(double *)(local_40 + local_24 * 8);
      *(double *)(local_40 + local_24 * 8) = dVar4 - dVar5;
      *(double *)(param_1 + local_24 * 8) = dVar4 + dVar5;
      *(double *)(local_44 + local_24 * 8) = dVar3 - local_1b4;
      *(double *)(local_3c + local_24 * 8) = dVar3 + local_1b4;
      local_24 = local_24 + local_30;
    }
    local_28 = uVar13;
    for (local_1e0 = 0; local_1e0 <= (int)local_28; local_1e0 = local_1e0 + 1) {
      uVar2 = *(undefined4 *)(&DAT_0805f584 + local_1e0 * 8);
      *(undefined4 *)(&local_fc + local_1e0) = *(undefined4 *)(&DAT_0805f580 + local_1e0 * 8);
      *(undefined4 *)((int)&local_fc + local_1e0 * 8 + 4) = uVar2;
      uVar2 = *(undefined4 *)(&DAT_0805f644 + local_1e0 * 8);
      *(undefined4 *)(&local_1ac + local_1e0) = *(undefined4 *)(&DAT_0805f640 + local_1e0 * 8);
      *(undefined4 *)((int)&local_1ac + local_1e0 * 8 + 4) = uVar2;
    }
    local_48 = 0;
    for (local_38 = param_3; (int)local_38 < local_34; local_38 = local_38 + param_3) {
      local_48 = local_48 + 1;
      local_1e0 = 0;
      while ((((byte)(local_48 >> ((byte)local_1e0 & 0x1f)) ^ 1) & 1) != 0) {
        local_1e0 = local_1e0 + 1;
      }
      local_1e0 = local_28 - local_1e0;
      local_1dc = (double)CONCAT44(*(undefined4 *)((int)&local_1ac + local_1e0 * 8 + 4),
                                   *(undefined4 *)(&local_1ac + local_1e0));
      local_1d4 = (double)CONCAT44(*(undefined4 *)((int)&local_fc + local_1e0 * 8 + 4),
                                   *(undefined4 *)(&local_fc + local_1e0));
      if (1 < local_1e0) {
        local_1e4 = (local_28 - local_1e0) + 2;
        while ((local_48 >> ((byte)local_1e4 & 0x1f) & 1U) != 0) {
          local_1e4 = local_1e4 + 1;
        }
        (&local_1ac)[local_1e0] =
             *(double *)(&DAT_0805f4c0 + local_1e0 * 8) *
             ((double)(&local_1b4)[local_1e0] + (double)(&local_1ac)[local_28 - local_1e4]);
        (&local_fc)[local_1e0] =
             *(double *)(&DAT_0805f4c0 + local_1e0 * 8) *
             ((&dStack_104)[local_1e0] + (double)(&local_fc)[local_28 - local_1e4]);
      }
      dVar3 = local_1d4 * local_1d4 - local_1dc * local_1dc;
      dVar4 = local_1d4 * local_1dc + local_1d4 * local_1dc;
      dVar5 = dVar3 * local_1d4 - dVar4 * local_1dc;
      local_1b4 = dVar4 * local_1d4 + dVar3 * local_1dc;
      local_24 = local_2c - local_38;
      for (local_20 = local_38; local_20 < (int)uVar14; local_20 = local_20 + local_30) {
        dVar6 = *(double *)(local_3c + local_24 * 8) * dVar4 +
                *(double *)(local_3c + local_20 * 8) * dVar3;
        dVar7 = *(double *)(local_3c + local_20 * 8) * dVar4 -
                *(double *)(local_3c + local_24 * 8) * dVar3;
        dVar8 = *(double *)(local_40 + local_24 * 8) * local_1dc +
                *(double *)(local_40 + local_20 * 8) * local_1d4;
        dVar9 = *(double *)(local_40 + local_20 * 8) * local_1dc -
                *(double *)(local_40 + local_24 * 8) * local_1d4;
        dVar10 = *(double *)(local_44 + local_24 * 8) * local_1b4 +
                 *(double *)(local_44 + local_20 * 8) * dVar5;
        dVar11 = *(double *)(local_44 + local_20 * 8) * local_1b4 -
                 *(double *)(local_44 + local_24 * 8) * dVar5;
        dVar12 = dVar8 - dVar10;
        dVar10 = dVar10 + dVar8;
        dVar8 = dVar9 - dVar11;
        dVar11 = dVar11 + dVar9;
        dVar9 = *(double *)(param_1 + local_20 * 8) - dVar6;
        *(double *)(local_44 + local_20 * 8) = dVar9 + dVar8;
        *(double *)(local_3c + local_20 * 8) = dVar9 - dVar8;
        dVar6 = *(double *)(param_1 + local_20 * 8) + dVar6;
        *(double *)(local_40 + local_20 * 8) = dVar6 - dVar10;
        *(double *)(param_1 + local_20 * 8) = dVar6 + dVar10;
        dVar6 = *(double *)(param_1 + local_24 * 8) - dVar7;
        *(double *)(local_44 + local_24 * 8) = dVar6 - dVar11;
        *(double *)(local_3c + local_24 * 8) = dVar6 + dVar11;
        dVar7 = *(double *)(param_1 + local_24 * 8) + dVar7;
        *(double *)(local_40 + local_24 * 8) = dVar7 - dVar12;
        *(double *)(param_1 + local_24 * 8) = dVar7 + dVar12;
        local_24 = local_24 + local_30;
      }
    }
  }
  return;
}


/* ==== FUN_0805e0b0 @ 0805e0b0 ==== */

undefined4 FUN_0805e0b0(void)

{
  code *pcVar1;
  undefined4 *puVar2;
  undefined4 uStack_c;
  
  puVar2 = &DAT_0805f9b0;
  pcVar1 = DAT_0805f9b0;
  while (pcVar1 != (code *)0xffffffff) {
    puVar2 = puVar2 + -1;
    (*pcVar1)();
    pcVar1 = (code *)*puVar2;
  }
  return uStack_c;
}


/* ==== FUN_0805e0e0 @ 0805e0e0 ==== */

void FUN_0805e0e0(void)

{
  return;
}


/* ==== _fini @ 0805e0f0 ==== */

void __regparm3 _fini(undefined4 param_1,undefined4 param_2)

{
  FUN_080489e0(param_2);
  return;
}


