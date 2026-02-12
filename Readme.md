*This project has been created as part of the 42 curriculum by aylee.*

## Description

philosophers 프로젝트는 **스레드**, **뮤텍스**, **프로젝트 동기화**의 기초를 알아갈 수 있는 과제입니다.
동시적으로 돌아가는 프로세스들을 관리하고, 경쟁 조건을 방지하며, 교착 상태를 예방하고 멀티스레드 상황에서 스레드 안전 작업을 보장하는 방법을 배우는 것이 목표입니다.

철학자들은 식사를 하기 위해서 포크(공유자원)을 사용해야 하며, 각 철학자는 동시에 각 두개의 포크가 필요합니다. 프로그램은 교착상태와 데이터 경쟁을 방지하면서 어떤 철학자도 굶주리지 않도록 보장해야 합니다.

## Instructions

### Compilation

Clone the repository and compile the project:
```bash
git clone git@vogsphere.42gyeongsan.kr:vogsphere/intra-uuid-98d41c7f-1693-4f30-bc46-eb1284825c39-7155758-aylee
cd philosophers
make
```

### Execution

다음의 방법으로 프로그램을 실행합니다.:
```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

**Parameters:**
- `number_of_philosophers`: 철학자(그리고 포크)의 수
- `time_to_die`: 철학자가 식사를 하지 않고 죽기까지의 시간(밀리초)
- `time_to_eat`: 철학자가 식사하는 데 걸리는 시간(밀리초)
- `time_to_sleep`: 철학자가 잠자는 데 보내는 시간(밀리초)
- `[number_of_times_each_philosopher_must_eat]`: (선택) 모든 철학자가 최소한 이 횟수만큼 식사하면 시뮬레이션이 중단됩니다

**Example:**
```bash
./philo 5 800 200 200
./philo 4 410 200 200 5
```

### Rules

- 철학자는 1부터 `number_of_philosophers`까지 번호가 매겨집니다
- 철학자 1은 철학자 N과 철학자 2 사이에 앉습니다
- 각 철학자는 식사를 하기 위해 두 개의 포크가 필요합니다
- 철학자가 죽거나 모든 철학자가 요구된 횟수만큼 식사했을 때 프로그램이 중단되어야 합니다
- 어떤 철학자도 굶주려서는 안 됩니다

## Resources

### 문서 및 자료
- [식사하는 철학자 문제 - Wikipedia](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [POSIX Threads Programming](https://hpc-tutorials.llnl.gov/posix/)
- [Mutex vs Semaphore](https://www.geeksforgeeks.org/mutex-vs-semaphore/)
- [교착 상태와 자원 할당 이해하기](https://www.cs.uic.edu/~jbell/CourseNotes/OperatingSystems/7_Deadlocks.html)

### 튜토리얼
- [C에서의 멀티스레딩](https://www.youtube.com/results?search_query=multithreading+in+c)
- [CodeVault - C에서의 Unix 스레드](https://code-vault.net/course/46qpfr0dne:1603732431896)

### AI 사용

이 프로젝트에서 AI(Claude)는 다음 작업에 사용되었습니다:

- **개념 이해**: 스레딩 개념, 뮤텍스 작업, 동기화 전략 설명
- **디버깅 지원**: 잠재적인 경쟁 조건 및 교착 상태 시나리오 식별
- **코드 리뷰**: 스레드 안전 구현을 위한 로직 검토
- **문서화**: README 구조 및 형식 생성

**AI 지원으로 작성된 부분:**
- 초기 프로젝트 구조 및 Makefile 템플릿
- README.md 형식 및 구성
- 코드 내 주석 및 문서화

**독립적으로 작성된 부분:**
- 핵심 알고리즘 구현
- 스레드 동기화 로직
- 죽음 감지 메커니즘
- 모든 디버깅 및 테스트

---

**참고:** 이 프로젝트는 42 Norm을 준수하며 과제에 명시된 허용된 함수만 사용합니다.