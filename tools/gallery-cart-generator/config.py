from dataclasses import dataclass

@dataclass
class FloppyConfig:
    model: str
    mount_point: str
    uuid: str
    outdir: str
    zipfile: str
    zip_extract_dir: str
    from_floppy: bool
    flash: bool
    logfile: str
    output_zipfile: str
    username: str
    email: str
    title: str
