# PC에서 스케치 로직 확인하기

[프로젝트 소개](../README.md) · [테스트 코드](./check.cpp)

테스트는 실제 스케치의 `setup()`과 `loop()`를 호출합니다. 이 폴더의 헤더가 Arduino GPIO, SPI, 시계와 RFID 리더기를 대신합니다. 실제 회로나 카드가 필요하지 않습니다.

C++17 컴파일러가 준비된 PC에서 저장소 최상위 폴더를 기준으로 실행합니다. 개인 설정을 넣지 않은 상태에서 테스트합니다.

```bash
g++ -std=c++17 -Itests tests/check.cpp -o check-default
./check-default
g++ -std=c++17 -DTEST_ENROLLED -Itests -Itests/fixture tests/check.cpp -o check-enrolled
./check-enrolled
```

Windows의 Visual Studio Developer Command Prompt에서는 다음 명령을 사용합니다.

```bat
cl /std:c++17 /utf-8 /Itests tests\check.cpp /Fe:check-default.exe
check-default.exe
echo %ERRORLEVEL%
cl /std:c++17 /utf-8 /DTEST_ENROLLED /Itests /Itests\fixture tests\check.cpp /Fe:check-enrolled.exe
check-enrolled.exe
echo %ERRORLEVEL%
```

성공하면 출력 없이 종료 코드 0을 반환합니다. 실패하면 검사에 걸린 소스 줄 번호를 반환합니다. 첫 실행은 미등록 기본값, 두 번째는 테스트 전용 가상 카드로 확인합니다.

검사 범위는 초기 GPIO 상태, 카드 미감지, 읽기 실패, 불일치, 길이 차이, 레지스터 오류 두 종류, 모의 승인, 릴레이 시간, 재초기화와 다음 거부 동작입니다. 시간 검사는 `delay()`에 전달한 값의 합을 확인합니다. 실제 전압, 코일 온도, 타이밍, 통신 복구 성공이나 물리 잠금 여부는 측정하지 않습니다.
