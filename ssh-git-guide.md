# SSH를 통한 Git 저장소 가져오기 가이드

## 서버 접속 정보
- **호스트**: 10.247.67.143
- **포트**: 8022
- **사용자**: u0_a231
- **비밀번호**: gitech3408@@

## 1단계: 서버에서 Git 저장소 경로 찾기

서버에 접속하여 Git 저장소 경로를 확인하세요:

```bash
ssh -p 8022 u0_a231@10.247.67.143
# 비밀번호: gitech3408@@

# 서버에서 실행할 명령어들:
pwd                    # 현재 경로 확인
find ~ -name "*.git" -type d 2>/dev/null | head -10  # Git 저장소 찾기
ls -la ~/repositories  # 일반적인 저장소 경로 확인
ls -la ~/git           # 다른 일반적인 경로 확인
```

## 2단계: SSH를 통한 Git 클론/가져오기

### 방법 1: 현재 디렉토리에 원격 저장소 추가

```powershell
# PowerShell에서 실행
cd D:\project\Juhyun_Archives\SDCA6GrinderShort

# 원격 저장소 추가 (저장소 경로를 알려주세요)
git remote add server ssh://u0_a231@10.247.67.143:8022/경로/저장소.git

# 서버에서 가져오기
git fetch server

# 서버의 main 브랜치를 현재 브랜치에 병합
git pull server main --allow-unrelated-histories
```

### 방법 2: 새로 클론하기

```powershell
# 현재 디렉토리에 클론
git clone ssh://u0_a231@10.247.67.143:8022/경로/저장소.git .

# 또는 새 디렉토리에 클론
git clone ssh://u0_a231@10.247.67.143:8022/경로/저장소.git 새폴더명
```

## 3단계: 비밀번호 자동 입력 (선택사항)

비밀번호를 매번 입력하지 않으려면 SSH 키를 서버에 등록하세요:

1. 로컬 공개키 확인:
   ```powershell
   Get-Content $env:USERPROFILE\.ssh\id_rsa.pub
   ```

2. 서버에 공개키 복사:
   ```bash
   ssh -p 8022 u0_a231@10.247.67.143
   # 서버에서 실행:
   mkdir -p ~/.ssh
   chmod 700 ~/.ssh
   # 로컬에서 복사한 공개키를 ~/.ssh/authorized_keys에 추가
   echo "공개키내용" >> ~/.ssh/authorized_keys
   chmod 600 ~/.ssh/authorized_keys
   ```

## 현재 설정된 SSH Config

SSH config 파일이 생성되었습니다:
- 위치: `$env:USERPROFILE\.ssh\config`
- 호스트 별칭: `git-server`

사용 예:
```powershell
git clone ssh://git-server/경로/저장소.git
```

## 주의사항

- 저장소 경로를 정확히 알아야 합니다
- 비밀번호 입력이 필요할 수 있습니다
- 서버의 Git 저장소가 bare repository인지 확인하세요 (.git 확장자 포함 여부)
