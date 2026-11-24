# demo.ps1 - guion de la demostracion en vivo
#
# Uso: powershell -ExecutionPolicy Bypass -File scripts/demo.ps1 [archivo.tur]
#      (por omision examples/demo.tur)
#
# Recorre las fases del traductor sobre un programa. Cada paso muestra un titulo y su
# resultado, y espera Enter antes del siguiente:
#   1. Programa fuente          4. Tabla de simbolos      7. Costos
#   2. Analisis lexico          5. Notaciones             8. Codigo objeto x86
#   3. Arbol sintactico         6. Cuadruplos             9. Ejecucion del ensamblador
# Al final borra el .asm, el .obj y el .exe generados.

param([string]$archivo = 'examples/demo.tur')

$ErrorActionPreference = 'Stop'

$raiz = Split-Path -Parent $PSScriptRoot
$turlang = Join-Path $raiz 'turlang.exe'
if (-not (Test-Path $turlang)) { $turlang = Join-Path $raiz 'turlang' }
if (-not (Test-Path $turlang)) {
    Write-Output "demo: no se encontro el ejecutable turlang en $raiz (compila con make)"
    exit 2
}
if (-not (Test-Path $archivo)) {
    Write-Output "demo: no existe $archivo"
    exit 2
}
if (-not $archivo.EndsWith('.tur')) {
    Write-Output "demo: el archivo debe tener extension .tur"
    exit 2
}

[Console]::OutputEncoding = New-Object System.Text.UTF8Encoding($false)
$ruta = (Resolve-Path $archivo).Path
$base = $ruta.Substring(0, $ruta.Length - 4)
$script:paso = 0

function Titulo([string]$texto) {
    $script:paso++
    Write-Host ''
    Write-Host ('=' * 70) -ForegroundColor DarkGray
    Write-Host "  $($script:paso). $texto" -ForegroundColor Yellow
    Write-Host ('=' * 70) -ForegroundColor DarkGray
    Write-Host ''
}

function Esperar {
    Write-Host ''
    Write-Host '[Enter para continuar]' -ForegroundColor DarkGray -NoNewline
    [void][Console]::ReadLine()
}

# Corre turlang con una bandera; con errores, la demostracion se detiene.
function Turlang([string]$bandera) {
    & $turlang $ruta $bandera
    if ($LASTEXITCODE -ne 0) {
        Write-Host "demo: turlang $bandera termino con codigo $LASTEXITCODE" -ForegroundColor Red
        exit 1
    }
}

try {
    Titulo 'Programa fuente'
    $numero = 0
    foreach ($linea in [System.IO.File]::ReadAllLines($ruta)) {
        $numero++
        Write-Host ('{0,3}  {1}' -f $numero, $linea)
    }
    Esperar

    Titulo 'Analisis lexico (--tokens)'
    Turlang '--tokens'
    Esperar

    Titulo 'Arbol sintactico (--arbol)'
    Turlang '--arbol'
    Esperar

    Titulo 'Tabla de simbolos y direcciones (--tabla)'
    Turlang '--tabla'
    Esperar

    Titulo 'Notaciones y pila semantica (--notaciones)'
    Turlang '--notaciones'
    Esperar

    Titulo 'Cuadruplos, tripletas y optimizacion (--cuadruplos)'
    Turlang '--cuadruplos'
    Esperar

    Titulo 'Costos antes y despues (--costos)'
    Turlang '--costos'
    Esperar

    Titulo 'Codigo objeto x86 (--asm, primeras 60 lineas)'
    Turlang '--asm'
    Write-Host ''
    Get-Content "$base.asm" -Encoding UTF8 -TotalCount 60 | ForEach-Object { Write-Host $_ }
    Esperar

    Titulo 'Ejecucion del ensamblador'
    & cmd.exe /c (Join-Path $PSScriptRoot 'ensamblar.bat') "$base.asm"
    if ($LASTEXITCODE -ne 0) {
        Write-Host 'demo: no se pudo ensamblar (se necesita SASM)' -ForegroundColor Red
        exit 1
    }
    Write-Host ''
    Write-Host "Salida de $([System.IO.Path]::GetFileName("$base.exe")):" -ForegroundColor Yellow
    & "$base.exe"
    Write-Host "(codigo de salida $LASTEXITCODE)" -ForegroundColor DarkGray
    Write-Host ''
    Write-Host 'Salida del interprete, para comparar:' -ForegroundColor Yellow
    & $turlang $ruta
    Write-Host ''
    Write-Host 'Fin de la demostracion.' -ForegroundColor Yellow
} finally {
    foreach ($extension in '.asm', '.obj', '.exe') {
        Remove-Item -ErrorAction SilentlyContinue "$base$extension"
    }
}
exit 0
