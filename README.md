# Deduplication Algorithm Performance Comparison

고급알고리즘 개인프로젝트

## 프로젝트 소개

데이터 크기와 중복률에 따른 중복 제거 알고리즘의
실행 시간 및 추가 메모리 사용량을 비교한다.

## 비교 알고리즘

- Brute Force
- Sort + Scan (Merge Sort)
- Hash Set (std::unordered_set)

## 실험 환경

- GitHub Codespaces
- AMD EPYC 7763 64-Core Processor
- GCC 13.3.0
- C++17, -O2
- Python 3

## 실험 조건

- 입력 크기: 100, 500, 1000, 5000, 10000
- 중복률: 0%, 10%, 50%, 90%
- 난수 seed: 42, 123, 2026
- 확장 실험: 50000, 100000
- 시간 측정: 1140회
- 메모리 측정: 228회

## 실행 방법

가상환경 생성 및 라이브러리 설치:

    python3 -m venv .venv
    source .venv/bin/activate
    pip install -r requirements.txt

정확성 검증:

    make test

성능 측정:

    make run

그래프 및 요약 CSV 생성:

    make analyze

## 파일 구성

- src/: 알고리즘 및 벤치마크 소스코드
- tests/: 정확성 검증 코드
- scripts/: 데이터 분석 코드
- results/: 원본 실험 데이터 및 요약 데이터
- figures/: 실험 결과 그래프

## AI 활용

ChatGPT를 활용하여 실험 설계, 알고리즘 구현,
검증 코드, 데이터 분석 및 보고서 작성을 지원받았다.
실험은 GitHub Codespaces에서 실제로 실행하였다.
