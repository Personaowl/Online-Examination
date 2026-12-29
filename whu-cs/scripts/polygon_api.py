"""Codeforces Polygon API client with SHA-512 request signing and .env support."""

from __future__ import annotations

import hashlib
import os
import random
import string
import time
from pathlib import Path
from typing import Any

import requests

BASE_URL = "https://polygon.codeforces.com/api"
REPO_ROOT = Path(__file__).resolve().parent.parent


class PolygonAPIError(RuntimeError):
    """Raised when Polygon returns status != OK or HTTP fails."""


def load_dotenv(env_path: Path | None = None) -> dict[str, str]:
    """Load simple KEY=VALUE pairs from .env without external dependencies."""
    path = env_path or (REPO_ROOT / ".env")
    loaded: dict[str, str] = {}
    if not path.exists():
        return loaded
    for raw_line in path.read_text(encoding="utf-8").splitlines():
        line = raw_line.strip()
        if not line or line.startswith("#") or "=" not in line:
            continue
        key, val = line.split("=", 1)
        key = key.strip()
        val = val.strip().strip('"').strip("'")
        loaded[key] = val
        os.environ.setdefault(key, val)
    return loaded


class PolygonClient:
    def __init__(
        self,
        api_key: str | None = None,
        api_secret: str | None = None,
        min_interval: float = 0.35,
        timeout: int = 60,
    ) -> None:
        load_dotenv()
        self.api_key = api_key or os.environ.get("POLYGON_API_KEY", "").strip()
        self.api_secret = api_secret or os.environ.get("POLYGON_API_SECRET", "").strip()
        self.min_interval = min_interval
        self.timeout = timeout
        self._last_call = 0.0
        self.session = requests.Session()

    def ensure_credentials(self) -> None:
        if (
            not self.api_key
            or not self.api_secret
            or self.api_key == "your_api_key_here"
            or self.api_secret == "your_api_secret_here"
        ):
            raise PolygonAPIError(
                "Missing POLYGON_API_KEY or POLYGON_API_SECRET. "
                f"Copy {REPO_ROOT / '.env.example'} to {REPO_ROOT / '.env'} and fill in your credentials."
            )

    @staticmethod
    def _bool_str(value: bool) -> str:
        return "true" if value else "false"

    def _sign(self, method: str, params: dict[str, Any]) -> dict[str, str]:
        self.ensure_credentials()
        rand = "".join(random.choices(string.ascii_lowercase + string.digits, k=6))
        signed: dict[str, str] = {}
        for k, v in params.items():
            if v is None:
                continue
            if isinstance(v, bool):
                signed[k] = self._bool_str(v)
            else:
                signed[k] = str(v)
        signed["apiKey"] = self.api_key
        signed["time"] = str(int(time.time()))

        sorted_items = sorted(signed.items(), key=lambda kv: (kv[0], kv[1]))
        query_raw = "&".join(f"{k}={v}" for k, v in sorted_items)
        payload = f"{rand}/{method}?{query_raw}#{self.api_secret}"
        digest = hashlib.sha512(payload.encode("utf-8")).hexdigest()
        signed["apiSig"] = rand + digest
        return signed

    def call(self, method: str, retries: int = 3, **params: Any) -> Any:
        url = f"{BASE_URL}/{method}"
        last_err: Exception | None = None
        for attempt in range(1, retries + 1):
            elapsed = time.monotonic() - self._last_call
            if elapsed < self.min_interval:
                time.sleep(self.min_interval - elapsed)
            signed = self._sign(method, params)
            self._last_call = time.monotonic()
            try:
                resp = self.session.post(url, data=signed, timeout=self.timeout)
            except requests.RequestException as exc:
                last_err = exc
                if attempt < retries:
                    time.sleep(1.5 * attempt)
                    continue
                raise PolygonAPIError(f"Network error calling {method}: {exc}") from exc

            try:
                body = resp.json()
            except ValueError as exc:
                if attempt < retries and resp.status_code >= 500:
                    time.sleep(1.5 * attempt)
                    continue
                raise PolygonAPIError(
                    f"Non-JSON response from {method} (HTTP {resp.status_code}): {resp.text[:300]}"
                ) from exc

            if body.get("status") == "OK":
                return body.get("result")

            comment = body.get("comment", "Unknown Polygon API error")
            if attempt < retries and resp.status_code >= 500:
                last_err = PolygonAPIError(f"{method} failed: {comment}")
                time.sleep(1.5 * attempt)
                continue
            raise PolygonAPIError(f"{method} failed (HTTP {resp.status_code}): {comment}")

        raise PolygonAPIError(f"{method} failed after {retries} attempts: {last_err}")

    # --- Problem lifecycle & metadata ---

    def problems_list(
        self,
        show_deleted: bool = False,
        problem_id: int | None = None,
        name: str | None = None,
    ) -> list[dict[str, Any]]:
        return self.call(
            "problems.list",
            showDeleted=show_deleted,
            id=problem_id,
            name=name,
        )

    def problem_create(self, name: str) -> dict[str, Any]:
        return self.call("problem.create", name=name)

    def problem_info(self, problem_id: int) -> dict[str, Any]:
        return self.call("problem.info", problemId=problem_id)

    def problem_update_info(
        self,
        problem_id: int,
        time_limit: int = 1000,
        memory_limit: int = 256,
        input_file: str = "stdin",
        output_file: str = "stdout",
        interactive: bool = False,
    ) -> None:
        self.call(
            "problem.updateInfo",
            problemId=problem_id,
            inputFile=input_file,
            outputFile=output_file,
            interactive=interactive,
            timeLimit=time_limit,
            memoryLimit=memory_limit,
        )

    def problem_save_tags(self, problem_id: int, tags: list[str]) -> None:
        cleaned = [t.strip().lower() for t in tags if t.strip()]
        self.call("problem.saveTags", problemId=problem_id, tags=",".join(cleaned))

    # --- Statements ---

    def problem_save_statement(
        self,
        problem_id: int,
        lang: str,
        name: str,
        legend: str,
        input_spec: str,
        output_spec: str,
        notes: str = "",
        tutorial: str = "",
        scoring: str | None = None,
        encoding: str = "UTF-8",
    ) -> None:
        self.call(
            "problem.saveStatement",
            problemId=problem_id,
            lang=lang,
            encoding=encoding,
            name=name.strip(),
            legend=legend,
            input=input_spec,
            output=output_spec,
            notes=notes,
            tutorial=tutorial,
            scoring=scoring,
        )

    # --- Files, validator, checker, solutions ---

    def problem_save_file(
        self,
        problem_id: int,
        file_type: str,
        name: str,
        content: str,
        source_type: str | None = None,
        check_existing: bool = False,
    ) -> None:
        self.call(
            "problem.saveFile",
            problemId=problem_id,
            type=file_type,
            name=name,
            file=content,
            sourceType=source_type,
            checkExisting=check_existing,
        )

    def problem_set_validator(self, problem_id: int, validator_name: str) -> None:
        self.call("problem.setValidator", problemId=problem_id, validator=validator_name)

    def problem_set_checker(self, problem_id: int, checker_name: str) -> None:
        self.call("problem.setChecker", problemId=problem_id, checker=checker_name)

    def problem_save_solution(
        self,
        problem_id: int,
        name: str,
        content: str,
        tag: str = "MA",
        source_type: str | None = None,
        check_existing: bool = False,
    ) -> None:
        self.call(
            "problem.saveSolution",
            problemId=problem_id,
            name=name,
            file=content,
            sourceType=source_type,
            tag=tag,
            checkExisting=check_existing,
        )

    # --- Tests, groups, points & generator script ---

    def problem_enable_points(self, problem_id: int, enable: bool = True) -> None:
        self.call("problem.enablePoints", problemId=problem_id, enable=enable)

    def problem_enable_groups(
        self,
        problem_id: int,
        testset: str = "tests",
        enable: bool = True,
    ) -> None:
        self.call("problem.enableGroups", problemId=problem_id, testset=testset, enable=enable)

    def problem_save_test_group(
        self,
        problem_id: int,
        group: str,
        testset: str = "tests",
        points_policy: str = "COMPLETE_GROUP",
        feedback_policy: str = "COMPLETE",
        dependencies: list[str] | None = None,
    ) -> None:
        deps = ",".join(dependencies) if dependencies else None
        self.call(
            "problem.saveTestGroup",
            problemId=problem_id,
            testset=testset,
            group=group,
            pointsPolicy=points_policy,
            feedbackPolicy=feedback_policy,
            dependencies=deps,
        )

    def problem_set_test_group(
        self,
        problem_id: int,
        test_group: str,
        test_indices: list[int],
        testset: str = "tests",
    ) -> None:
        indices_str = ",".join(str(i) for i in test_indices)
        self.call(
            "problem.setTestGroup",
            problemId=problem_id,
            testset=testset,
            testGroup=test_group,
            testIndices=indices_str,
        )

    def problem_save_test(
        self,
        problem_id: int,
        test_index: int,
        test_input: str | None = None,
        testset: str = "tests",
        use_in_statements: bool | None = None,
        check_existing: bool = False,
        description: str | None = None,
        test_group: str | None = None,
        test_points: float | None = None,
    ) -> None:
        self.call(
            "problem.saveTest",
            problemId=problem_id,
            testset=testset,
            testIndex=test_index,
            testInput=test_input,
            testUseInStatements=use_in_statements,
            checkExisting=check_existing,
            testDescription=description,
            testGroup=test_group,
            testPoints=test_points,
        )

    def problem_save_script(
        self,
        problem_id: int,
        source: str,
        testset: str = "tests",
    ) -> None:
        self.call(
            "problem.saveScript",
            problemId=problem_id,
            testset=testset,
            source=source,
        )

    def problem_tests(self, problem_id: int, testset: str = "tests") -> list[dict[str, Any]]:
        return self.call("problem.tests", problemId=problem_id, testset=testset)

    # --- Commit & package ---

    def problem_commit_changes(
        self,
        problem_id: int,
        message: str = "Synced via whu-polygon script",
        minor_changes: bool = True,
    ) -> None:
        self.call(
            "problem.commitChanges",
            problemId=problem_id,
            minorChanges=minor_changes,
            message=message,
        )

    def problem_build_package(
        self,
        problem_id: int,
        full: bool = True,
        verify: bool = True,
    ) -> None:
        self.call(
            "problem.buildPackage",
            problemId=problem_id,
            full=full,
            verify=verify,
        )

    def problem_packages(self, problem_id: int) -> list[dict[str, Any]]:
        return self.call("problem.packages", problemId=problem_id)


def main() -> None:
    """Quick connectivity check: python scripts/polygon_api.py"""
    client = PolygonClient()
    problems = client.problems_list()
    print(f"Connected to Polygon! Found {len(problems)} problems in your account.")


if __name__ == "__main__":
    main()
