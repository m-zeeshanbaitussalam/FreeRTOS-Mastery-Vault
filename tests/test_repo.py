import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


class TestMasteryVault(unittest.TestCase):
    def test_portal_and_examples(self):
        for fn in ("index.html", "drill_app.html", "flashcards.html", "Anki_Deck.csv"):
            self.assertTrue((ROOT / "docs" / fn).is_file(), f"Missing {fn}")
        self.assertGreaterEqual(len(list((ROOT / "code_examples").rglob("*"))), 10)


if __name__ == "__main__":
    unittest.main()
