# Activate the venv and run pytest -q
$venvActivate = Join-Path $PSScriptRoot '.venv\Scripts\Activate.ps1'
if (Test-Path $venvActivate) {
    & $venvActivate
} else {
    Write-Host "Warning: virtualenv activate script not found at $venvActivate"
}

pytest -q
