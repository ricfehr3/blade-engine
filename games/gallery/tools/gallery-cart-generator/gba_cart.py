import subprocess

def is_gba_cart_valid() -> bool:
    try:
        output = subprocess.check_output(
            ["./check-valid-cart.sh"],
            text=True
        )
        return "Header Checksum" in output and "Valid" in output
    except subprocess.CalledProcessError:
        return False
