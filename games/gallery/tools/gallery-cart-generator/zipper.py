import zipfile
import os

def Ziparchive(cfg):
    zip_path = cfg.output_zipfile
    folder_to_zip = cfg.outdir + "/extracted"
    file_to_zip = "../../../../blade-engine.gba"

    with zipfile.ZipFile(cfg.output_zipfile, 'w', zipfile.ZIP_DEFLATED) as zipf:
        # Add individual file
        zipf.write(file_to_zip, arcname=os.path.basename(file_to_zip))

        # Walk through folder
        for root, dirs, files in os.walk(folder_to_zip):
            for file in files:
                file_path = os.path.join(root, file)
                arcname = os.path.relpath(file_path, start=os.path.dirname(folder_to_zip))
                zipf.write(file_path, arcname=arcname)
