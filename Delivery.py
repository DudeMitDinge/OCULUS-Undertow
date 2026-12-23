"""Publish installer, matching source archive and SHA-256 list as separate files."""
import hashlib
import shutil


def sha(f):
    with f.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()

def check(test, why):
    if not test:
        raise ValueError(why)

def source_info(msi, source):
    return dict(name=msi.stem+"-Source.zip", sha256=sha(source), size=source.stat().st_size)

def publish_pair(msi, source, output, *, checksums=None):
    """Keep the corresponding source beside the MSI, including on re-runs."""
    output.mkdir(parents=True, exist_ok=True)
    info = source_info(msi, source)
    pair = [(msi, output/msi.name, sha(msi)), (source, output/info["name"], info["sha256"])]
    sums = output/(checksums or msi.stem+"-SHA256SUMS.txt")
    lines = "".join(f"{digest}  {target.name}\n" for _, target, digest in pair).encode("utf-8")
    for _, target, digest in pair:
        check(not target.exists() or sha(target)==digest, "Version already exists: "+str(target))
    check(not sums.exists() or sums.read_bytes()==lines, "Archive previous checksums first: "+str(sums))
    # Make the source available before the installer.
    for src, target, digest in reversed(pair):
        if not target.exists():
            with target.open("xb") as dst, src.open("rb") as stream:
                shutil.copyfileobj(stream, dst)
        check(sha(target)==digest, "Distribution copy: "+str(target))
    if not sums.exists():
        with sums.open("xb") as f:
            f.write(lines)
    return info
