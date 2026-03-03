# SysmonPatchTool

Ferramenta pessoal para análise forense e simulação de técnicas anti-CDFR (Counter Digital Forensics and Recovery) em ambientes controlados.

---

## O que faz

O SysmonPatchTool localiza o processo do serviço de Event Log do Windows e aplica um patch em memória no `NtWriteFile` do processo alvo, suprimindo temporariamente a escrita de eventos do Sysmon. Após um intervalo configurável, os bytes originais são restaurados automaticamente — nenhuma alteração permanente é feita no sistema.

O patch aplicado é simples: os primeiros 6 bytes do stub `NtWriteFile` são substituídos por `MOV EAX, 0 / RET`, fazendo a função retornar `STATUS_SUCCESS` sem escrever nada.

Fluxo básico:
1. Localiza o PID do serviço `eventlog` via SCM
2. Habilita `SeDebugPrivilege` no processo chamador
3. Abre o processo alvo com permissões de leitura/escrita de memória
4. Resolve `NtWriteFile` dentro do `ntdll.dll` do alvo
5. Aplica o patch via `NtProtectVirtualMemory` + `NtWriteVirtualMemory`
6. Monitora o canal `Microsoft-Windows-Sysmon/Operational` para detectar silêncio
7. Restaura os bytes originais automaticamente (padrão: 30 segundos)

---

## Estrutura

```
SysmonPatchTool/
├── include/
│   ├── SysmonPatchLib.hpp       # API pública
│   └── SysmonPatchTypes.hpp     # Tipos, enums, callbacks
├── src/
│   ├── api/
│   │   └── SysmonPatchLib.cpp   # Facade da biblioteca
│   └── core/
│       ├── SysmonPatchTool.cpp  # Engine principal
│       └── SysmonPatchTool.hpp
└── examples/
    ├── basic_usage/main.cpp
    └── advanced_usage/main.cpp  # CLI interativa com callbacks
```

---

## Build

- Visual Studio 2022, MSVC v143
- C++17
- x64 Release
- Executar como **Administrador**

---

## Uso básico

```cpp
#include <SysmonPatchLib.hpp>
using namespace SysmonPatch;

int main() {
    if (!Library::Initialize()) return 1;

    Library::Patch([]() {
        // callback disparado quando o Sysmon para de gerar eventos
    });

    Sleep(60000);

    Library::Restore();
    Library::Shutdown();
}
```

---

## Configuração

```cpp
PatchConfig config{};
config.restoreDelayMs       = 30000; // restaura após 30s
config.eventAgeThresholdSec = 10;    // considera "silêncio" após 10s sem eventos
config.autoRestore          = true;
Library::SetConfig(config);
```

---

## Casos de uso

- Simular janelas de evasão em pipelines de SIEM/EDR para medir o tempo de detecção
- Treinar analistas de resposta a incidentes com blind spots controlados
- Estudar o comportamento de ferramentas forenses quando o Sysmon é silenciado
- Validar integridade e continuidade do pipeline de logs

---

## Aviso

Usar apenas em sistemas próprios ou com autorização explícita. O uso em ambientes de produção ou sem permissão pode ser ilegal.