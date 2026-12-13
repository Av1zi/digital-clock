$ErrorActionPreference = 'Stop'

Push-Location -LiteralPath $PSScriptRoot
try {
    New-Item -ItemType Directory -Force -Path build | Out-Null
    & sdcc -mmcs51 --model-small --iram-size 128 --code-size 2048 --opt-code-size --Werror -o build/clock.ihx clock.c
    if ($LASTEXITCODE -ne 0) {
        throw "SDCC failed with exit code $LASTEXITCODE."
    }
    Copy-Item -LiteralPath build/clock.ihx -Destination clock.hex
}
finally {
    Pop-Location
}
