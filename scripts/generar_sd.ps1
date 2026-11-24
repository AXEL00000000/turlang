# generar_sd.ps1 - genera los .turc para la tarjeta SD del prototipo
#
# 1. Borra los .turc que hubiera en dist/sd/ (la crea si no existe).
# 2. Compila cada .tur de esp32/programas/ (en orden alfabetico) con turlang --esp32.
#    Si alguno tiene errores, se detiene y los muestra.
# 3. Mueve cada .turc a dist/sd/ e imprime la lista. Esos archivos se copian a la
#    raiz de la SD.

$ErrorActionPreference = 'Stop'

$raiz = Split-Path -Parent $PSScriptRoot
$turlang = Join-Path $raiz 'turlang.exe'
if (-not (Test-Path $turlang)) { $turlang = Join-Path $raiz 'turlang' }
if (-not (Test-Path $turlang)) {
    Write-Output "generar_sd: no se encontro el ejecutable turlang en $raiz (compila con make)"
    exit 1
}

$programas = Join-Path $raiz 'esp32\programas'
$destino = Join-Path $raiz 'dist\sd'

# 1. Carpeta de salida
New-Item -ItemType Directory -Force -Path $destino | Out-Null
Get-ChildItem $destino -Filter '*.turc' -File | Remove-Item -Force

# 2 y 3. Compilar y mover
$fuentes = @(Get-ChildItem $programas -Filter '*.tur' -File | Sort-Object Name)
$generados = @()
foreach ($fuente in $fuentes) {
    $turc = [System.IO.Path]::ChangeExtension($fuente.FullName, '.turc')
    if (Test-Path $turc) { Remove-Item -Force $turc }

    # Con 'Stop', PowerShell 5.1 trata como excepcion lo que turlang escribe en stderr.
    $ErrorActionPreference = 'Continue'
    $salida = & $turlang $fuente.FullName --esp32 2>&1
    $codigo = $LASTEXITCODE
    $ErrorActionPreference = 'Stop'
    if ($codigo -ne 0 -or -not (Test-Path $turc)) {
        Write-Output "generar_sd: $($fuente.Name) tiene errores:"
        $salida | ForEach-Object { Write-Output "  $_" }
        if (Test-Path $turc) { Remove-Item -Force $turc }
        exit 1
    }
    Move-Item -Force $turc $destino
    $generados += [System.IO.Path]::GetFileName($turc)
}

Write-Output "generar_sd: $($generados.Count) archivos .turc en dist/sd (copialos a la raiz de la SD)"
foreach ($g in $generados) { Write-Output "  $g" }
exit 0
