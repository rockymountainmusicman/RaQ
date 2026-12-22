; RaQ by uFx Audio: installs RaQ.vst3 into the shared VST3 folder (C:\Program Files\Common Files\VST3),
; where every VST3 host looks. Built by the GitHub workflow; by hand:
;   ISCC /DMyVersion=0.1.0 /DDist=<folder holding RaQ.vst3> installer\RaQ.iss

#ifndef MyVersion
  #define MyVersion "0.1.0"
#endif
#ifndef Dist
  #define Dist "..\dist"
#endif

[Setup]
AppId={{D41B0A6E-52C7-4B19-8E35-71F60C9A2B84}
AppName=RaQ
AppVersion={#MyVersion}
AppPublisher=uFx Audio
DefaultDirName={commoncf64}\VST3
DisableDirPage=yes
DisableProgramGroupPage=yes
UsePreviousAppDir=no
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
OutputBaseFilename=RaQ-{#MyVersion}-Setup
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
UninstallDisplayName=RaQ VST3 (uFx Audio)

[Files]
Source: "{#Dist}\RaQ.vst3\*"; DestDir: "{commoncf64}\VST3\RaQ.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs

[UninstallDelete]
Type: filesandordirs; Name: "{commoncf64}\VST3\RaQ.vst3"
