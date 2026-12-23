"""Build and unpack a single OCULUS Windows x64 release. Never install."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
from tempfile import TemporaryDirectory
import uuid
from xml.etree import ElementTree as ET
from zipfile import ZipFile, ZIP_DEFLATED
from Delivery import check, sha, publish_pair, source_info

ROOT = Path(__file__).resolve().parent
PINS = {
    "wix": "f30ef0c74e2a986126539c5780be93ac24e8136eaf723b1937b26272703ae173",
    "ui": "5ef2c707614b9f70b6bbadd2d4abcb4124efee215e9b16bfbc80113079a604c7",
}
SDK = "modules/juce_audio_processors_headless/format_types/VST3_SDK/LICENSE.txt"

def archive(dest, doc):
    files = [ROOT / f for f in ("BUILD.txt","Build.ps1","Package.py","Delivery.py","Product.wxs",doc,"Release.json")]
    files += [f for part in ("Plugin","JUCE-9.0.7") for f in (ROOT/part).rglob("*") if f.is_file()]
    entries = {}
    with ZipFile(dest,"x",compression=ZIP_DEFLATED,compresslevel=5) as z:
        for f in sorted(files):
            name = f.relative_to(ROOT).as_posix()
            check(f.resolve()==f and f.suffix.lower() not in
                  {".exe",".dll",".vst3",".obj",".pdb",".f32",".dmp",".wav",".zip",".lib",".msi"}, name)
            entries[name] = sha(f)
            z.write(f,name)
    with ZipFile(dest) as z:
        check(len(z.namelist()) == len(entries) and
              all(hashlib.sha256(z.read(n)).hexdigest()==v for n,v in entries.items()), "Source archive")
    return len(entries)

def rtf(path, doc):
    txt = (ROOT/doc).read_text(encoding="utf-8-sig")+"\n\n"+(ROOT/"Plugin/LICENSE").read_text(encoding="utf-8")
    txt = txt.replace("\\","\\\\").replace("{","\\{").replace("}","\\}")
    start = r"{\rtf1\ansi\ansicpg1252\deff0{\fonttbl{\f0 Segoe UI;}}\f0\fs18 "
    body = (start+txt.replace("\n","\\par\n")+"}").encode("cp1252")
    path.write_bytes(b"".join(bytes((b,)) if b<128 else b"\\'%02x"%b for b in body))

def check_upgrade_languages(msi, upgrade):
    # WiX 5 does not round-trip IgnoreLanguage on MajorUpgrade. Read the
    # actual Windows Installer Upgrade rows with a read-only database handle.
    import ctypes as c
    api=c.WinDLL("msi")
    handle=c.c_uint
    db,view=handle(),handle()
    def ok(code):
        check(code==0,"MSI database error "+str(code))
    ok(api.MsiOpenDatabaseW(str(msi),None,c.byref(db)))
    rows=[]
    try:
        sql="SELECT `UpgradeCode`, `Language`, `ActionProperty` FROM `Upgrade`"
        ok(api.MsiDatabaseOpenViewW(db,sql,c.byref(view)))
        ok(api.MsiViewExecute(view,0))
        while True:
            row=handle()
            status=api.MsiViewFetch(view,c.byref(row))
            if status==259:
                break
            ok(status)
            try:
                values=[]
                for field in range(1,4):
                    buf=c.create_unicode_buffer(256)
                    length=c.c_uint(len(buf))
                    ok(api.MsiRecordGetStringW(row,field,buf,c.byref(length)))
                    values.append(buf.value)
                rows.append(values)
            finally:
                api.MsiCloseHandle(row)
    finally:
        if view.value:
            api.MsiViewClose(view)
            api.MsiCloseHandle(view)
        api.MsiCloseHandle(db)
    check(any(action=="WIX_UPGRADE_DETECTED" for _,_,action in rows) and
          all(code.strip("{}").upper()==upgrade and not language for code,language,_ in rows),
          "Cross-language upgrade rows "+repr(rows))
    return rows

def build(tools, output):
    meta = json.loads((ROOT/"Release.json").read_text(encoding="utf-8-sig"))
    product, ver = meta["product"],meta["version"]
    english = meta.get("language")=="en-US"
    doc="README.txt" if english else "Hinweise.txt"
    check(re.fullmatch(r"[A-Za-z][A-Za-z0-9]+",product) and re.fullmatch(r"[1-9]\d*\.\d+\.\d+",ver), "Release name")
    upgrade = str(uuid.UUID(meta["upgrade"])).upper()
    name = "OCULUS "+product
    bundle = ROOT/"out"/("Oculus"+product+"_artefacts")/"Release/VST3"/(name+".vst3")
    module = Path("Contents/x86_64-win")/bundle.name
    manifest = Path("Contents/Resources/moduleinfo.json")
    juce = ROOT/"JUCE-9.0.7"
    info = (bundle/manifest).read_text(encoding="utf-8-sig")
    ids = re.findall(r'"CID": "([A-F0-9]+)"',info)
    check(len(ids)==2 and re.findall(r'"Version": "([^"]+)"',info)==[ver]*3, "VST3 product version")
    blob = (bundle/module).read_bytes().lower()
    check(blob[:2]==b"mz" and b".pdb" not in blob, "Release module")
    for folder in (ROOT,Path.home()):
        for value in (str(folder),folder.as_posix()):
            for codec in ("utf-8","utf-16le"):
                check(value.lower().encode(codec) not in blob,"Local paths in module")
    output.mkdir(parents=True,exist_ok=True)
    msi = output/f"OCULUS-{product}-{ver}-Windows-x64.msi"
    check(not msi.exists(),str(msi)+" already exists")
    with TemporaryDirectory(dir=output) as temp:
        w=Path(temp)
        for key,pin in PINS.items():
            src=tools/(key+".5.0.2.nupkg")
            check(sha(src)==pin,key)
            with ZipFile(src) as z:
                z.extractall(w/key)
        wix=["dotnet","--roll-forward","Major",w/"wix/tools/net6.0/any/wix.dll"]
        def run(*args):
            env=dict(os.environ,DOTNET_CLI_HOME=str(w),DOTNET_CLI_TELEMETRY_OPTOUT="1",DOTNET_NOLOGO="1",TEMP=str(w),TMP=str(w))
            subprocess.run([*wix,*args],check=True,cwd=w,env=env,timeout=300)
        source=w/(name+" Source.zip")
        count=archive(source,doc)
        rtf(w/("License.rtf" if english else "Lizenz.rtf"),doc)
        shutil.copyfile(ROOT/doc,w/doc)
        payload=dict(Module=bundle/module,ModuleInfo=bundle/manifest,Readme=w/doc,
                     AGPL=ROOT/"Plugin/LICENSE",JuceLicense=juce/"LICENSE.md",VstLicense=juce/SDK)
        expected={k:sha(f) for k,f in payload.items()}
        args=[]
        for k,v in dict(Product=product,Version=ver,Upgrade=upgrade,Project=ROOT,Work=w,Bundle=bundle,Juce=juce).items():
            args.extend(["-d",f"{k}={v}"])
        run("build",ROOT/"Product.wxs","-arch","x64","-culture","en-US" if english else "de-DE","-ext",
            w/"ui/wixext5/WixToolset.UI.wixext.dll","-pdbtype","none","-intermediateFolder",w/"obj",
            "-out",w/msi.name,*args)
        run("msi","decompile",w/msi.name,"-x",w/"check","-o",w/"check.wxs","-intermediateFolder",w/"verify")
        extracted={f.name:f for f in (w/"check/File").rglob("*") if f.is_file()}
        check({k:sha(f) for k,f in extracted.items()}==expected,"Corrupt MSI payload")
        root=ET.parse(w/"check.wxs")
        pkg=root.find("{*}Package")
        check(pkg.get("Name")==name and pkg.get("Version")==ver and pkg.get("Language")==("1033" if english else "1031") and
              pkg.get("UpgradeCode").strip("{}").upper()==upgrade,"MSI metadata")
        check(pkg.find("{*}MajorUpgrade").get("AllowSameVersionUpgrades")=="yes","Upgrade")
        if english:
            upgradeRows=check_upgrade_languages(w/msi.name,upgrade)
            readme=pkg.find(".//{*}File[@Id='Readme']")
            check(readme is not None and readme.get("Name")==doc,"English documentation "+str(readme.attrib if readme is not None else None))
        check(pkg.find(".//{*}StandardDirectory[@Id='CommonFiles64Folder']/{*}Directory[@Name='VST3']/{*}Directory[@Name='"+bundle.name+"']") is not None, "VST3 path")
        check(len(pkg.findall(".//{*}File"))==len(payload)==6 and pkg.find(".//{*}Dialog") is not None,"Installer UI")
        out=output/"unpacked"/bundle.name
        for key, rel in [("Module",module),("ModuleInfo",manifest)]:
            (out/rel).parent.mkdir(exist_ok=True,parents=True)
            shutil.copyfile(extracted[key],out/rel)
        result=dict(name=msi.name,version=ver,upgrade=upgrade,ids=ids,files=expected,sourceEntries=count,
                    sha256=sha(w/msi.name),size=(w/msi.name).stat().st_size)
        result["source"]=publish_pair(w/msi.name,source,output,checksums="SHA256SUMS.txt")
        if english:
            result["language"]="en-US"
            result["crossLanguageUpgrade"]=True
            result["upgradeRows"]=upgradeRows
        check(sha(msi)==result["sha256"],"Copy failed")
        (output/"package.json").write_text(json.dumps(result,indent=2),encoding="utf-8")
        print(msi.name,count,"separate sources, 6 verified installer files",flush=True)

if __name__=="__main__":
    parser=argparse.ArgumentParser()
    parser.add_argument("--tools",type=Path,default=ROOT/"packager")
    parser.add_argument("--output",type=Path,default=ROOT/"Package")
    args=parser.parse_args()
    build(args.tools.resolve(),args.output.resolve())
