# GitHub Personal Access Token 생성 및 설정 가이드

## 1단계: GitHub에서 토큰 생성

### 1-1. GitHub 웹사이트 접속
1. 브라우저에서 https://github.com 접속
2. 우측 상단 프로필 아이콘 클릭
3. **Settings** 클릭

### 1-2. Developer settings로 이동
1. 왼쪽 메뉴 맨 아래 **Developer settings** 클릭
2. 왼쪽 메뉴에서 **Personal access tokens** 클릭
3. **Tokens (classic)** 선택

### 1-3. 새 토큰 생성
1. **Generate new token** 버튼 클릭
2. **Generate new token (classic)** 선택

### 1-4. 토큰 설정
1. **Note**: 토큰 설명 입력 (예: "SDCA6GrinderShort Project")
2. **Expiration**: 만료 기간 선택 (예: 90 days 또는 No expiration)
3. **Select scopes**: 권한 선택
   - ✅ **repo** (전체 체크)
     - `repo:status`
     - `repo_deployment`
     - `public_repo`
     - `repo:invite`
     - `security_events`
   - ✅ **workflow** (GitHub Actions 사용 시)

### 1-5. 토큰 생성 및 복사
1. 맨 아래 **Generate token** 버튼 클릭
2. ⚠️ **중요**: 생성된 토큰을 즉시 복사하세요! (한 번만 표시됩니다)
   - 토큰은 `ghp_` 또는 `github_pat_`로 시작합니다
   - 예: `ghp_xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx`

---

## 2단계: Git에 토큰 설정

### 방법 1: Remote URL에 토큰 포함 (간단한 방법)

터미널에서 실행:

```powershell
cd d:\project\Juhyun_Archives\SDCA6GrinderShort

# 토큰을 URL에 포함하여 설정
git remote set-url origin https://hyuni3408:YOUR_TOKEN@github.com/hyuni3408/Test.git

# 확인
git remote -v
```

**YOUR_TOKEN** 부분을 실제 생성한 토큰으로 바꾸세요.

### 방법 2: Git Credential Manager 사용 (권장)

#### Windows Credential Manager에 저장

```powershell
cd d:\project\Juhyun_Archives\SDCA6GrinderShort

# 기존 인증 정보 삭제 (있는 경우)
cmdkey /delete:LegacyGeneric:target=git:https://github.com

# push 시도 (인증 정보 입력 프롬프트가 나타남)
git push origin main
```

프롬프트가 나타나면:
- **Username**: `hyuni3408` 입력
- **Password**: 생성한 Personal Access Token 입력 (일반 비밀번호 아님!)

#### Git Credential Helper 설정

```powershell
# Git Credential Manager 사용 설정
git config --global credential.helper manager-core

# 또는 Windows Credential Manager 사용
git config --global credential.helper wincred
```

### 방법 3: 환경 변수 사용 (고급)

```powershell
# PowerShell에서 환경 변수 설정 (현재 세션만)
$env:GIT_ASKPASS = "echo"
$env:GIT_TERMINAL_PROMPT = "0"

# 또는 토큰을 직접 설정
$env:GITHUB_TOKEN = "YOUR_TOKEN"
```

---

## 3단계: Push 테스트

```powershell
cd d:\project\Juhyun_Archives\SDCA6GrinderShort

# 현재 상태 확인
git status

# Remote URL 확인
git remote -v

# Push 시도
git push origin main
```

---

## 문제 해결

### 403 Forbidden 오류
- 토큰에 `repo` 권한이 있는지 확인
- 토큰이 만료되지 않았는지 확인
- 저장소가 private인 경우 토큰에 private 저장소 접근 권한이 있는지 확인

### 인증 정보 캐시 삭제
```powershell
# Windows Credential Manager에서 삭제
cmdkey /list | Select-String -Pattern "github"
cmdkey /delete:LegacyGeneric:target=git:https://github.com

# Git Credential Helper 캐시 삭제
git credential-manager-core erase
```

### 토큰 확인
```powershell
# Remote URL에 토큰이 포함되어 있는지 확인 (보안상 주의!)
git remote -v
```

---

## 보안 주의사항

⚠️ **중요**:
- 토큰은 비밀번호처럼 다루세요
- 토큰을 코드나 공개 저장소에 올리지 마세요
- `.gitignore`에 토큰 파일이 포함되어 있는지 확인하세요
- 토큰이 노출되면 즉시 GitHub에서 삭제하세요

---

## 현재 설정된 Remote URL 확인

```powershell
git remote -v
```
